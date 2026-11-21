// SPDX-License-Identifier: MIT
/* joy_syntax.cpp -- see joy_syntax.h. */

#include "joy_syntax.h"

#include <cctype>
#include <tree_sitter/api.h>

#include <algorithm>
#include <cstring>
#include <unordered_map>
#include <unordered_set>

extern "C" const TSLanguage *tree_sitter_joy(void);
extern "C" const TSLanguage *tree_sitter_joydsp(void);
extern "C" const char *dsp_builtin_name(int i, int *n_inputs); /* libdsp */

namespace joy_code {

/* --- dialects and vocabulary ---------------------------------------------- */

const char *dialect_name(Dialect d) { return d == DialectDsp ? "dsp" : "joy"; }

bool dialect_find(const std::string &name, Dialect *out) {
	for (int d = 0; d < DialectCount; ++d)
		if (name == dialect_name((Dialect)d)) {
			*out = (Dialect)d;
			return true;
		}
	return false;
}

bool dialect_for_path(const std::string &path, Dialect *out) {
	const size_t dot = path.find_last_of("./");
	if (dot == std::string::npos || path[dot] != '.')
		return false;
	std::string ext = path.substr(dot + 1);
	for (char &c : ext)
		c = (char)std::tolower((unsigned char)c);
	return dialect_find(ext, out);
}

namespace {

struct JoyRow {
	const char *name;
	const char *sig;
	bool combinator;
};

const JoyRow kJoyRows[] = {
#include "joy_words.inc"
};

std::vector<Word> joy_words() {
	std::vector<Word> v;
	for (const JoyRow &r : kJoyRows)
		v.push_back(Word{r.name, r.sig, r.combinator ? Combinator : Builtin});
	for (const char *k : {"LIBRA", "DEFINE", "HIDE", "IN", "END", "MODULE", "PRIVATE", "PUBLIC", "CONST", "INLINE"})
		v.push_back(Word{k, "", Keyword});
	return v;
}

bool dsp_special(const std::string &n) {
	const bool input = n.size() == 3 && n[0] == 'i' && n[1] == 'n' && n[2] >= '0' && n[2] <= '9';
	return input || n == "sr" || n == "ms" || n.compare(0, 6, "fbread") == 0 || n.compare(0, 7, "fbwrite") == 0;
}

std::vector<Word> dsp_words() {
	std::vector<Word> v;
	int n_in = 0;
	for (int i = 0; const char *name = dsp_builtin_name(i, &n_in); ++i) {
		const std::string n = name;
		const TokenType role = (n == "let" || n == "param") ? Keyword : dsp_special(n) ? Special : Builtin;
		std::string sig;
		if (n_in >= 0)
			sig = std::to_string(n_in) + (n_in == 1 ? " input" : " inputs");
		v.push_back(Word{n, sig, role});
	}
	v.push_back(Word{"def", "", Keyword});
	return v;
}

struct Vocab {
	std::vector<Word> words;
	std::unordered_map<std::string, size_t> index;
};

const Vocab &vocab(Dialect d) {
	static const Vocab *v[DialectCount] = {};
	if (!v[d]) {
		Vocab *n = new Vocab;
		n->words = d == DialectDsp ? dsp_words() : joy_words();
		std::stable_sort(n->words.begin(), n->words.end(),
						 [](const Word &a, const Word &b) { return a.name < b.name; });
		/* first entry wins: the Joy table lists a few names twice */
		n->words.erase(std::unique(n->words.begin(), n->words.end(),
								   [](const Word &a, const Word &b) { return a.name == b.name; }),
					   n->words.end());
		for (size_t i = 0; i < n->words.size(); ++i)
			n->index[n->words[i].name] = i;
		v[d] = n;
	}
	return *v[d];
}

/* Overlap rule: the smaller node wins; on equal size the later pattern wins.
 * `@name` is classified from the vocabulary and the document's definitions. */
const char kJoyQuery[] = R"scm(
(symbol) @name
(library_keyword) @keyword
"==" @keyword
[(boolean) (null)] @constant
[(integer) (float)] @number
(character) @char
[(string) (interpolated_string)] @string
[(line_comment) (block_comment)] @comment
(shell_escape) @special
[(operator) (cons_operator)] @operator
(definition name: (symbol) @function)
["[" "]" "{" "}" "v[" "m["] @bracket
["." ";" (semicolon)] @operator
)scm";

const char kDspQuery[] = R"scm(
(identifier) @name
["def" "let" "param"] @keyword
(definition name: (identifier) @function)
(param_definition name: (identifier) @function)
(binding name: (identifier) @special)
(binding_list name: (identifier) @special)
(param name: (identifier) @special)
(number) @number
(operator) @operator
(binding_list "|" @bracket)
(comment) @comment
)scm";

constexpr int kCaptureName = TokenTypeCount; /* classify by text */

const TSLanguage *language(Dialect d) { return d == DialectDsp ? tree_sitter_joydsp() : tree_sitter_joy(); }

bool is_comment(const char *t) {
	return !std::strcmp(t, "line_comment") || !std::strcmp(t, "block_comment") || !std::strcmp(t, "comment");
}

bool is_name_node(const char *t) {
	return !std::strcmp(t, "symbol") || !std::strcmp(t, "identifier") || !std::strcmp(t, "operator");
}

} // namespace

const std::vector<Word> &vocabulary(Dialect d) { return vocab(d).words; }

const Word *find_word(Dialect d, const std::string &name) {
	const Vocab &v = vocab(d);
	auto it = v.index.find(name);
	return it == v.index.end() ? nullptr : &v.words[it->second];
}

const char *token_type_name(TokenType t) {
	static const char *const names[TokenTypeCount] = {
		"default", "keyword", "builtin", "function", "combinator", "constant", "string",
		"char",    "number",  "special", "comment",  "bracket",    "operator"};
	return (t >= 0 && t < TokenTypeCount) ? names[t] : "?";
}

/* -1 = an unknown capture name, ignored. */
static int type_for_capture(const std::string &name) {
	if (name == "name")
		return kCaptureName;
	for (int t = 0; t < TokenTypeCount; ++t)
		if (name == token_type_name((TokenType)t))
			return t;
	return -1;
}

/* --- lifecycle and parsing ----------------------------------------------- */

Syntax::Syntax(Dialect d) : mDialect(d) {
	mParser = ts_parser_new();
	ts_parser_set_language(mParser, language(d));
	mCursor = ts_query_cursor_new();
	build_query();
	line_index();
}

Syntax::~Syntax() {
	reset_tree();
	if (mQuery)
		ts_query_delete(mQuery);
	ts_query_cursor_delete(mCursor);
	ts_parser_delete(mParser);
}

void Syntax::reset_tree() {
	if (mTree)
		ts_tree_delete(mTree);
	mTree = nullptr;
}

void Syntax::set_dialect(Dialect d) {
	if (d == mDialect)
		return;
	mDialect = d;
	reset_tree();
	ts_parser_set_language(mParser, language(d));
	if (mQuery)
		ts_query_delete(mQuery);
	mQuery = nullptr;
	build_query();
	mRevision = -1;
	std::fill(mLineValid.begin(), mLineValid.end(), false);
}

void Syntax::build_query() {
	const char *src = mDialect == DialectDsp ? kDspQuery : kJoyQuery;
	uint32_t err_offset = 0;
	TSQueryError err = TSQueryErrorNone;
	mQuery = ts_query_new(language(mDialect), src, (uint32_t)std::strlen(src), &err_offset, &err);
	mCaptureType.clear();
	if (!mQuery)
		return; /* a bug in the query: tests assert this never happens */
	const uint32_t ncap = ts_query_capture_count(mQuery);
	mCaptureType.resize(ncap);
	for (uint32_t i = 0; i < ncap; ++i) {
		uint32_t len = 0;
		const char *name = ts_query_capture_name_for_id(mQuery, i, &len);
		mCaptureType[i] = type_for_capture(std::string(name, len));
	}
}

void Syntax::line_index() {
	mLineStarts.assign(1, 0);
	for (size_t i = 0; i < mText.size(); ++i)
		if (mText[i] == '\n')
			mLineStarts.push_back((int)i + 1);
	mLineTokens.assign(mLineStarts.size(), std::vector<Token>());
	mLineValid.assign(mLineStarts.size(), false);
}

int Syntax::line_of(int offset) const {
	auto it = std::upper_bound(mLineStarts.begin(), mLineStarts.end(), offset);
	return (int)(it - mLineStarts.begin()) - 1;
}

int Syntax::line_end(int line) const {
	return line + 1 < line_count() ? mLineStarts[(size_t)line + 1] - 1 : (int)mText.size();
}

static TSPoint point_of(const std::vector<int> &starts, int offset) {
	auto it = std::upper_bound(starts.begin(), starts.end(), offset);
	const int row = (int)(it - starts.begin()) - 1;
	return TSPoint{(uint32_t)row, (uint32_t)(offset - starts[(size_t)row])};
}

void Syntax::update(const std::string &text, int revision) {
	if (mTree && revision == mRevision)
		return;
	mRevision = revision;
	if (mTree && text == mText)
		return;

	if (mTree) {
		/* The edit is the span where old and new differ. */
		const size_t n0 = mText.size(), n1 = text.size(), lim = std::min(n0, n1);
		size_t p = 0;
		while (p < lim && mText[p] == text[p])
			++p;
		size_t s = 0;
		while (s < lim - p && mText[n0 - 1 - s] == text[n1 - 1 - s])
			++s;
		TSInputEdit e;
		e.start_byte = (uint32_t)p;
		e.old_end_byte = (uint32_t)(n0 - s);
		e.new_end_byte = (uint32_t)(n1 - s);
		e.start_point = point_of(mLineStarts, (int)p);
		e.old_end_point = point_of(mLineStarts, (int)(n0 - s));
		mText = text;
		line_index();
		e.new_end_point = point_of(mLineStarts, (int)(n1 - s));
		ts_tree_edit(mTree, &e);
	} else {
		mText = text;
		line_index();
	}
	TSTree *t = ts_parser_parse_string(mParser, mTree, mText.data(), (uint32_t)mText.size());
	reset_tree();
	mTree = t;
	++mParses;
	std::fill(mLineValid.begin(), mLineValid.end(), false);
}

bool Syntax::has_error() const { return mTree && ts_node_has_error(ts_tree_root_node(mTree)); }

/* --- highlight ------------------------------------------------------------ */

/* Names defined in the document: top-level definitions. */
static std::unordered_set<std::string> defined_names(TSNode root, const std::string &text) {
	std::unordered_set<std::string> out;
	const uint32_t n = ts_node_named_child_count(root);
	for (uint32_t i = 0; i < n; ++i) {
		const TSNode c = ts_node_named_child(root, i);
		const TSNode name = ts_node_child_by_field_name(c, "name", 4);
		if (!ts_node_is_null(name)) {
			const uint32_t a = ts_node_start_byte(name), b = ts_node_end_byte(name);
			out.insert(text.substr(a, b - a));
		}
	}
	return out;
}

const std::vector<Token> &Syntax::tokens(int line) {
	static const std::vector<Token> kEmpty;
	if (line < 0 || line >= line_count() || !mTree)
		return kEmpty;
	if (mLineValid[(size_t)line])
		return mLineTokens[(size_t)line];

	const int ls = mLineStarts[(size_t)line];
	const int le = line_end(line);
	std::vector<Token> &out = mLineTokens[(size_t)line];
	out.clear();
	mLineValid[(size_t)line] = true;
	if (le <= ls)
		return out;

	struct Span {
		int a, b;
		uint32_t size, pattern;
		TokenType type;
	};
	std::vector<Span> spans;
	bool have_defs = false;
	std::unordered_set<std::string> defs;
	if (mQuery) {
		ts_query_cursor_set_byte_range(mCursor, (uint32_t)ls, (uint32_t)le);
		ts_query_cursor_exec(mCursor, mQuery, ts_tree_root_node(mTree));
		TSQueryMatch m;
		while (ts_query_cursor_next_match(mCursor, &m)) {
			for (uint16_t k = 0; k < m.capture_count; ++k) {
				const int ct = mCaptureType[m.captures[k].index];
				if (ct < 0)
					continue;
				const int a = (int)ts_node_start_byte(m.captures[k].node);
				const int b = (int)ts_node_end_byte(m.captures[k].node);
				if (b <= ls || a >= le)
					continue;
				TokenType t = (TokenType)ct;
				if (ct == kCaptureName) {
					const std::string s = mText.substr((size_t)a, (size_t)(b - a));
					if (const Word *w = find_word(mDialect, s)) {
						t = w->role;
					} else {
						if (!have_defs) {
							defs = defined_names(ts_tree_root_node(mTree), mText);
							have_defs = true;
						}
						t = defs.count(s) ? Function : Default;
					}
				}
				spans.push_back(Span{std::max(a, ls), std::min(b, le), (uint32_t)(b - a), m.pattern_index, t});
			}
		}
	}
	std::sort(spans.begin(), spans.end(), [](const Span &x, const Span &y) {
		return x.size != y.size ? x.size > y.size : x.pattern < y.pattern;
	});
	std::vector<unsigned char> role((size_t)(le - ls), (unsigned char)Default);
	for (const Span &s : spans)
		std::fill(role.begin() + (s.a - ls), role.begin() + (s.b - ls), (unsigned char)s.type);

	int i = 0;
	const int n = le - ls;
	while (i < n) {
		int j = i + 1;
		while (j < n && role[(size_t)j] == role[(size_t)i])
			++j;
		out.push_back(Token{i, j - i, (TokenType)role[(size_t)i]});
		i = j;
	}
	return out;
}

/* --- brackets ------------------------------------------------------------- */

static char partner_of(char c) {
	switch (c) {
	case '(': return ')';
	case '[': return ']';
	case '{': return '}';
	case ')': return '(';
	case ']': return '[';
	case '}': return '{';
	}
	return 0;
}

static bool is_opener(char c) { return c == '(' || c == '[' || c == '{'; }
static bool is_closer(char c) { return c == ')' || c == ']' || c == '}'; }

/* The one-byte bracket leaf exactly at `off`, or a null node. "v[" and "m["
 * are two bytes and do not match; their "]" pairs with nothing. */
static TSNode bracket_leaf(TSNode root, int off, char *c) {
	TSNode n = ts_node_descendant_for_byte_range(root, (uint32_t)off, (uint32_t)off + 1);
	if (ts_node_is_null(n) || ts_node_child_count(n) != 0 || ts_node_is_named(n) || ts_node_is_missing(n) ||
		(int)ts_node_start_byte(n) != off || ts_node_end_byte(n) != (uint32_t)off + 1)
		return TSNode{};
	const char *t = ts_node_type(n);
	if (!t || std::strlen(t) != 1 || !partner_of(t[0]))
		return TSNode{};
	*c = t[0];
	return n;
}

/* DSP `let | a b |`: the pipe at `off` pairs with the other pipe of its
 * binding_list when it is the opener (`first`) or the closer. */
static bool pipe_pair(TSNode root, const std::string &text, int off, bool first, BracketMatch *r) {
	if (off < 0 || off >= (int)text.size() || text[(size_t)off] != '|')
		return false;
	const TSNode n = ts_node_descendant_for_byte_range(root, (uint32_t)off, (uint32_t)off + 1);
	const TSNode p = ts_node_parent(n);
	if (ts_node_is_null(p) || std::strcmp(ts_node_type(p), "binding_list") != 0)
		return false;
	const TSNode a = ts_node_child(p, 0), b = ts_node_child(p, ts_node_child_count(p) - 1);
	if (ts_node_is_missing(a) || ts_node_is_missing(b) || !ts_node_eq(n, first ? a : b))
		return false;
	r->first = (int)ts_node_start_byte(a);
	r->second = (int)ts_node_start_byte(b);
	return true;
}

BracketMatch Syntax::match_bracket(int caret) const {
	BracketMatch r;
	if (!mTree)
		return r;
	const TSNode root = ts_tree_root_node(mTree);
	if (mDialect == DialectDsp &&
		(pipe_pair(root, mText, caret, true, &r) || pipe_pair(root, mText, caret - 1, false, &r)))
		return r;
	char c = 0;
	TSNode n{};
	const int len = (int)mText.size();
	if (caret < len && is_opener(mText[(size_t)caret]))
		n = bracket_leaf(root, caret, &c);
	if (ts_node_is_null(n) && caret > 0 && is_closer(mText[(size_t)caret - 1]))
		n = bracket_leaf(root, caret - 1, &c);
	if (ts_node_is_null(n))
		return r;

	/* Brackets pair up among siblings: nested pairs live inside child nodes, and
	 * an ERROR parent keeps flat tokens, so count depth over the siblings. */
	const TSNode parent = ts_node_parent(n);
	if (ts_node_is_null(parent))
		return r;
	const bool open = is_opener(c);
	const char want = partner_of(c);
	const uint32_t count = ts_node_child_count(parent);
	int self = -1;
	for (uint32_t i = 0; i < count; ++i)
		if (ts_node_eq(ts_node_child(parent, i), n))
			self = (int)i;
	if (self < 0)
		return r;
	int depth = 0;
	for (int i = self + (open ? 1 : -1); i >= 0 && i < (int)count; i += open ? 1 : -1) {
		const TSNode s = ts_node_child(parent, (uint32_t)i);
		if (ts_node_is_named(s) || ts_node_is_missing(s))
			continue;
		const char *t = ts_node_type(s);
		if (!t || std::strlen(t) != 1)
			continue;
		if (t[0] == c)
			++depth;
		else if (t[0] == want && depth-- == 0) {
			const int a = (int)ts_node_start_byte(n), b = (int)ts_node_start_byte(s);
			r.first = std::min(a, b);
			r.second = std::max(a, b);
			return r;
		}
	}
	return r;
}

/* --- indentation ---------------------------------------------------------- */

int leading_ws(const std::string &line) {
	int i = 0;
	while (i < (int)line.size() && (line[(size_t)i] == ' ' || line[(size_t)i] == '\t'))
		++i;
	return i;
}

int Syntax::line_indent(int line) const {
	const int a = mLineStarts[(size_t)line];
	int i = a;
	while (i < (int)mText.size() && (mText[(size_t)i] == ' ' || mText[(size_t)i] == '\t'))
		++i;
	return i - a;
}

/* Keywords after which a Joy definition list starts. */
static bool opens_definitions(const char *t) {
	for (const char *k : {"LIBRA", "DEFINE", "HIDE", "IN", "PRIVATE", "PUBLIC", "MODULE", "CONST", "INLINE"})
		if (!std::strcmp(t, k))
			return true;
	return false;
}

int Syntax::indent_at(int caret, int tab) const {
	caret = std::max(0, std::min(caret, (int)mText.size()));
	const int line = line_of(caret);
	const int ls = mLineStarts[(size_t)line];
	const int own = std::min(line_indent(line), caret - ls);
	/* Blank up to the caret, or a comment line: keep the indentation. */
	if (own == caret - ls || mText[(size_t)(ls + own)] == '#' || !mTree)
		return own;

	const TSNode root = ts_tree_root_node(mTree);
	for (TSNode n = ts_node_descendant_for_byte_range(root, (uint32_t)caret, (uint32_t)caret); !ts_node_is_null(n);
		 n = ts_node_parent(n))
		if (!std::strcmp(ts_node_type(n), "string") && (int)ts_node_start_byte(n) < caret &&
			caret < (int)ts_node_end_byte(n))
			return own;

	struct Open {
		char c;
		int row;
		int follow; /* column of the first leaf after it on its row, -1 = none */
	};
	std::vector<Open> stack;
	const char *last = nullptr; /* type of the last significant leaf */
	int last_row = -1;

	TSTreeCursor cur = ts_tree_cursor_new(root);
	bool done = false;
	while (!done) {
		const TSNode n = ts_tree_cursor_current_node(&cur);
		const int a = (int)ts_node_start_byte(n);
		if (a >= caret)
			break;
		if (ts_node_child_count(n) > 0 && ts_tree_cursor_goto_first_child(&cur))
			continue;
		/* a leaf */
		const int b = (int)ts_node_end_byte(n);
		const char *t = ts_node_type(n);
		if (b <= caret && b > a && !is_comment(t)) {
			const TSPoint p = ts_node_start_point(n);
			if (!stack.empty() && stack.back().follow < 0 && stack.back().row == (int)p.row)
				stack.back().follow = (int)p.column;
			const char c = std::strlen(t) == 1 ? t[0] : 0;
			if (is_opener(c))
				stack.push_back(Open{c, (int)p.row, -1});
			else if (is_closer(c) && !stack.empty() && stack.back().c == partner_of(c))
				stack.pop_back();
			last = t;
			last_row = (int)p.row;
		}
		while (!ts_tree_cursor_goto_next_sibling(&cur)) {
			if (!ts_tree_cursor_goto_parent(&cur)) {
				done = true;
				break;
			}
		}
	}
	ts_tree_cursor_delete(&cur);

	if (!stack.empty()) {
		const Open &o = stack.back();
		return o.follow >= 0 ? o.follow : line_indent(o.row) + tab;
	}
	if (mDialect == DialectJoy && last) {
		if (!std::strcmp(last, "."))
			return 0;
		if (opens_definitions(last))
			return line_indent(last_row) + tab;
	}
	return own;
}

int Syntax::reindent_at(int caret, int tab) const {
	(void)tab;
	if (caret <= 0 || caret > (int)mText.size())
		return -1;
	if (!is_closer(mText[(size_t)caret - 1]))
		return -1;
	const int line = line_of(caret - 1);
	const int cur = line_indent(line);
	if (mLineStarts[(size_t)line] + cur != caret - 1)
		return -1; /* the closer is not the first thing on the line */
	const BracketMatch m = match_bracket(caret);
	if (!m.valid())
		return -1;
	const int want = line_indent(line_of(m.first));
	return want != cur ? want : -1;
}

/* --- evaluation span ------------------------------------------------------ */

/* True when `n` ends a Joy unit: "." itself, or a node whose last leaf is ".". */
static bool ends_unit(TSNode n) {
	while (!ts_node_is_null(n)) {
		if (!std::strcmp(ts_node_type(n), ".") && !ts_node_is_missing(n))
			return true;
		const uint32_t k = ts_node_child_count(n);
		if (k == 0)
			return false;
		n = ts_node_child(n, k - 1);
	}
	return false;
}

EvalSpan Syntax::eval_span(int caret, int sel_start, int sel_end, EvalMode mode) const {
	EvalSpan s;
	const int len = (int)mText.size();
	if (mode == EvalModeDocument) {
		if (len > 0) {
			s.start = 0;
			s.end = len;
		}
		return s;
	}
	if (sel_start >= 0 && sel_end > sel_start) {
		s.start = sel_start;
		s.end = std::min(sel_end, len);
		return s;
	}
	caret = std::max(0, std::min(caret, len));
	const int line = line_of(caret);
	auto blank = [&](int l) { return mLineStarts[(size_t)l] + line_indent(l) >= line_end(l); };

	if (mode == EvalModeBlock && mTree && mDialect == DialectJoy) {
		/* Units: runs of top-level items, each ending with '.'; the last may not. */
		const TSNode root = ts_tree_root_node(mTree);
		const uint32_t count = ts_node_child_count(root);
		EvalSpan best;
		auto consider = [&](int a, int b) {
			const int r0 = line_of(a), r1 = line_of(std::max(a, b - 1));
			if (line < r0 || line > r1)
				return false;
			/* From the line start, unless an earlier unit ends on that line. */
			const int ls = mLineStarts[(size_t)r0];
			EvalSpan u;
			u.start = ls + line_indent(r0) == a ? ls : a;
			u.end = b;
			if (a <= caret && caret <= b) {
				best = u;
				return true;
			}
			if (!best.has_value())
				best = u;
			return false;
		};
		int a = -1, b = -1;
		bool hit = false;
		for (uint32_t i = 0; i < count && !hit; ++i) {
			const TSNode c = ts_node_child(root, i);
			if (is_comment(ts_node_type(c)) || ts_node_end_byte(c) == ts_node_start_byte(c))
				continue;
			if (a < 0)
				a = (int)ts_node_start_byte(c);
			b = (int)ts_node_end_byte(c);
			if (ends_unit(c)) {
				hit = consider(a, b);
				a = -1;
			}
		}
		if (!hit && a >= 0)
			consider(a, b);
		if (best.has_value())
			return best;
	}

	if (mode == EvalModeBlock && mTree && mDialect == DialectDsp && !blank(line)) {
		/* Line kinds from the top-level nodes: 'd' definition, 'e' expression. */
		std::vector<char> kind((size_t)line_count(), 0);
		const TSNode root = ts_tree_root_node(mTree);
		const uint32_t count = ts_node_named_child_count(root);
		for (uint32_t i = 0; i < count; ++i) {
			const TSNode c = ts_node_named_child(root, i);
			const char *t = ts_node_type(c);
			if (is_comment(t))
				continue;
			const int r = (int)ts_node_start_point(c).row;
			if (r < line_count())
				kind[(size_t)r] = (!std::strcmp(t, "definition") || !std::strcmp(t, "param_definition")) ? 'd' : 'e';
		}
		if (kind[(size_t)line] == 'e') {
			int r0 = line, r1 = line;
			while (r0 > 0 && kind[(size_t)r0 - 1] == 'e')
				--r0;
			while (r1 + 1 < line_count() && kind[(size_t)r1 + 1] == 'e')
				++r1;
			s.start = mLineStarts[(size_t)r0];
			s.end = line_end(r1);
			return s;
		}
	}

	if (!blank(line)) {
		s.start = mLineStarts[(size_t)line];
		s.end = line_end(line);
	}
	return s;
}

/* --- status bar ------------------------------------------------------------ */

std::vector<SyntaxError> Syntax::errors() const {
	std::vector<SyntaxError> out;
	if (!mTree || !has_error())
		return out;
	TSTreeCursor cur = ts_tree_cursor_new(ts_tree_root_node(mTree));
	bool done = false;
	while (!done) {
		const TSNode n = ts_tree_cursor_current_node(&cur);
		bool descend = ts_node_has_error(n);
		if (ts_node_is_missing(n)) {
			const int a = (int)ts_node_start_byte(n);
			out.push_back(SyntaxError{a, a, std::string("missing ") + ts_node_type(n)});
			descend = false;
		} else if (ts_node_is_error(n)) {
			out.push_back(SyntaxError{(int)ts_node_start_byte(n), (int)ts_node_end_byte(n), "syntax error"});
			descend = false;
		}
		if (descend && ts_tree_cursor_goto_first_child(&cur))
			continue;
		while (!ts_tree_cursor_goto_next_sibling(&cur)) {
			if (!ts_tree_cursor_goto_parent(&cur)) {
				done = true;
				break;
			}
		}
	}
	ts_tree_cursor_delete(&cur);
	return out;
}

std::string Syntax::word_at(int caret) const {
	if (!mTree)
		return "";
	const TSNode root = ts_tree_root_node(mTree);
	for (int off : {caret, caret - 1}) {
		if (off < 0 || off >= (int)mText.size())
			continue;
		/* named: Joy's `operator` node wraps an anonymous "+" leaf */
		const TSNode n = ts_node_named_descendant_for_byte_range(root, (uint32_t)off, (uint32_t)off + 1);
		if (ts_node_is_null(n) || !is_name_node(ts_node_type(n)))
			continue;
		const uint32_t a = ts_node_start_byte(n), b = ts_node_end_byte(n);
		return mText.substr(a, b - a);
	}
	return "";
}

/* --- dedent --------------------------------------------------------------- */

std::string dedent(const std::string &code) {
	int common = -1;
	size_t i = 0;
	while (i <= code.size()) {
		size_t e = code.find('\n', i);
		if (e == std::string::npos)
			e = code.size();
		const std::string line = code.substr(i, e - i);
		const int ws = leading_ws(line);
		if (ws < (int)line.size() && line[(size_t)ws] != '\r')
			common = common < 0 ? ws : std::min(common, ws);
		i = e + 1;
	}
	if (common <= 0)
		return code;
	std::string out;
	out.reserve(code.size());
	i = 0;
	while (i <= code.size()) {
		size_t e = code.find('\n', i);
		const bool last = e == std::string::npos;
		if (last)
			e = code.size();
		const std::string line = code.substr(i, e - i);
		out += line.substr(std::min((size_t)common, (size_t)leading_ws(line)));
		if (!last)
			out += '\n';
		i = e + 1;
	}
	return out;
}

} // namespace joy_code
