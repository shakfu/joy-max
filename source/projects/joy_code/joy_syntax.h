// SPDX-License-Identifier: MIT
/* joy_syntax.h -- tree-sitter analysis for `joy_code`, in two dialects:
 *
 *   - Joy: tree-sitter-joy (source/projects/joy/tree-sitter-joy), statements
 *     end with '.'.
 *   - DSP: tree-sitter-joydsp (grammars/), the libdsp RPN dialect, one
 *     definition per line.
 *
 * One `Syntax` holds a copy of the document and its parse tree. `update()`
 * reparses incrementally: the edit is recovered as the changed span between
 * the old and new text (common prefix and suffix), so `Buffer` needs no edit
 * log. Everything else answers from that tree:
 *
 *   - per-line highlight tokens (cached per line per revision); names are
 *     classified from the dialect's vocabulary,
 *   - bracket pairs (only real bracket leaves: those in strings or comments
 *     are not leaves of type "[" etc., so they never match),
 *   - the indentation of a new line,
 *   - the span Cmd-Return evaluates,
 *   - parse errors and the name under the caret, for the status bar.
 *
 * Offsets are UTF-8 bytes, the same unit as `Buffer`. No Max dependency.
 */

#pragma once

#include <string>
#include <vector>

struct TSParser;
struct TSTree;
struct TSQuery;
struct TSQueryCursor;

namespace joy_code {

enum Dialect { DialectJoy = 0, DialectDsp = 1, DialectCount };

const char *dialect_name(Dialect d); /* "joy", "dsp" */
bool dialect_find(const std::string &name, Dialect *out);
/* Dialect named by the extension of `path` (".joy", ".dsp", any case). */
bool dialect_for_path(const std::string &path, Dialect *out);

/* Highlight roles. Each maps to one color attribute of the object. */
enum TokenType {
	Default = 0,
	Keyword,    /* DEFINE, ==, def, let, param */
	Builtin,    /* primitives */
	Function,   /* name being defined */
	Combinator, /* primitives that take a quoted program: map, ifte, linrec */
	Constant,   /* true, false, null */
	String,
	Char,       /* 'a */
	Number,
	Special,    /* DSP inputs, feedback taps, sr, ms, bound names; Joy shell escape */
	Comment,
	Bracket,
	Operator,
	TokenTypeCount
};

const char *token_type_name(TokenType t);

/* A builtin word of a dialect. */
struct Word {
	std::string name;
	std::string sig; /* stack signature, "" when unknown */
	TokenType role;  /* Builtin, Combinator, Keyword or Special */
};

/* Builtin vocabulary of `d`, sorted by name. */
const std::vector<Word> &vocabulary(Dialect d);
const Word *find_word(Dialect d, const std::string &name); /* null when absent */

/* Line-relative token. The tokens of a line cover it with no gaps. */
struct Token {
	int col;    /* byte offset inside the line */
	int length; /* bytes */
	TokenType type;
};

struct BracketMatch {
	int first = -1;
	int second = -1;
	bool valid() const { return first >= 0 && second >= 0; }
};

enum EvalMode {
	EvalModeBlock = 0,   /* Cmd-Return: selection, else the unit under the caret, else line */
	EvalModeLine = 1,    /* Shift-Return: selection, else line */
	EvalModeDocument = 2 /* Cmd-Shift-Return: everything */
};

struct EvalSpan {
	int start = -1; /* byte, inclusive */
	int end = -1;   /* byte, exclusive */
	bool has_value() const { return start >= 0 && end > start; }
};

struct SyntaxError {
	int start = 0, end = 0; /* bytes; equal for a missing token */
	std::string message;
};

class Syntax {
  public:
	explicit Syntax(Dialect d = DialectJoy);
	~Syntax();
	Syntax(const Syntax &) = delete;
	Syntax &operator=(const Syntax &) = delete;

	/* Switches grammar; the next update() parses from scratch. */
	void set_dialect(Dialect d);
	Dialect dialect() const { return mDialect; }

	/* Brings the tree up to date. A no-op when `revision` is unchanged. */
	void update(const std::string &text, int revision);

	const std::string &text() const { return mText; }
	int line_count() const { return (int)mLineStarts.size(); }

	/* Tokens of `line`, cached until the next revision. */
	const std::vector<Token> &tokens(int line);

	/* Partner of the bracket after the caret (an opener) or before it (a closer). */
	BracketMatch match_bracket(int caret) const;

	/* Spaces for a new line inserted at `caret`. */
	int indent_at(int caret, int tabwidth) const;

	/* New indentation for the line of `caret` after a closer was typed at
	 * `caret - 1`; -1 = leave it. */
	int reindent_at(int caret, int tabwidth) const;

	/* What to evaluate. `sel_start == sel_end` means no selection. Block mode:
	 * Joy takes the run of top-level items that ends with '.'; DSP takes a
	 * definition line, or the paragraph of expression lines. */
	EvalSpan eval_span(int caret, int sel_start, int sel_end, EvalMode mode) const;

	/* ERROR and MISSING nodes, in document order. */
	std::vector<SyntaxError> errors() const;

	/* The name or operator touching `caret`, "" when none. */
	std::string word_at(int caret) const;

	/* Test instrumentation. */
	int parses() const { return mParses; }
	bool has_error() const;

  private:
	void build_query();
	void reset_tree();
	void line_index();
	int line_of(int offset) const;
	int line_indent(int line) const;
	int line_end(int line) const;

	Dialect mDialect;
	TSParser *mParser = nullptr;
	TSTree *mTree = nullptr;
	TSQuery *mQuery = nullptr;
	TSQueryCursor *mCursor = nullptr;
	std::vector<int> mCaptureType; /* query capture index -> TokenType, or kCaptureName/-1 */

	std::string mText;
	int mRevision = -1;
	int mParses = 0;
	std::vector<int> mLineStarts;
	std::vector<std::vector<Token>> mLineTokens;
	std::vector<bool> mLineValid;
};

/* Removes the leading whitespace common to every non-blank line, so an
 * indented line or selection can be evaluated. */
std::string dedent(const std::string &code);

/* Spaces + tabs at the start of `line`. */
int leading_ws(const std::string &line);

} // namespace joy_code
