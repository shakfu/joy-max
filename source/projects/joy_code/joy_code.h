// SPDX-License-Identifier: MIT
/* joy_code.h -- shared state of the joy_code Max object. */

#pragma once

#include "ext.h"
#include "ext_obex.h"
#include "jgraphics.h"
#include "jpatcher_api.h"

#include "core/completion.h"
#include "core/editor.h"
#include "core/layout.h"
#include "core/palette.h"
#include "core/snippets.h"
#include "core/words.h"
#include "joy_syntax.h"

#include <string>
#include <vector>

namespace jc {

/* Font metrics, measured once per font size. */
struct Metrics {
	double size = -1;
	double cw = 7, lh = 15, base = 12; /* cell width, line height, baseline from row top */
	t_jfont *font = nullptr;
};

/* Box-local geometry derived from the box size, metrics and attributes. */
struct Geom {
	double w = 0, h = 0;
	double title_h = 0, status_h = 0;
	double gutter_w = 0;
	double text_x = 0, text_r = 0; /* text area left edge (row cell 0) and right edge */
	double view_y = 0, view_h = 0; /* rows area */
	double sb_x = 0;               /* scroll bar left edge */
	int cols = 0;                  /* wrap width in cells, 0 = no wrap */
};

/* C++ state of one box; heap allocated, owned by the Max struct. */
struct State {
	long id = 0; /* key in the box registry */

	Editor ed; /* declared before `layout`: Layout points to it */
	Layout layout;
	joy_code::Syntax syntax;
	std::vector<joy_code::SyntaxError> errors; /* of syntax at errors_rev */
	int errors_rev = -1;
	Words words;
	CompletionSession comp;
	Metrics m;
	double box_w = 420, box_h = 140; /* last known size (clocks have no view) */
	double hscroll = 0;              /* pixels, only when wrap is off */
	int goal = -1;                   /* goal cell for visual Up/Down */

	bool ready = false;     /* new() finished */
	bool focused = false;
	bool no_reload = false; /* set @file without reading it */

	/* Snippets. */
	Snippets snips;
	std::string snip_path; /* resolved path of the loaded file */
	long long snip_mtime = 0, snip_size = -1;

	/* Clocks (owned, freed in free). */
	t_clock *write_clock = nullptr;  /* autowrite 400 ms after the last edit */
	t_clock *blink_clock = nullptr;  /* evaluation flash, every 25 ms */
	t_clock *scroll_clock = nullptr; /* autoscroll while drag-selecting */
	bool write_pending = false;

	/* Evaluation flash. */
	bool blinking = false;
	int blink_start = 0, blink_end = 0;
	unsigned blink_t0 = 0;

	/* Mouse. */
	bool selecting = false, thumb_drag = false;
	double thumb_grab = 0;
	double mouse_x = 0, mouse_y = 0;
	int clicks = 0;
	unsigned click_t = 0;
	double click_x = 0, click_y = 0;
	bool autoscroll = false; /* scroll_clock armed */
};

} // namespace jc

struct t_joy_code {
	t_jbox box;
	void *outlet;
	jc::State *st;

	/* Attributes. */
	t_symbol *theme;
	double fontsize;
	long tabwidth;
	long linenumbers, titlebar, matchbrackets, wrap, blink, completion, statusbar, autoclose, autoload;
	long readonly, autowrite;
	long autorun; /* send the document once the patcher has loaded */
	long blinkduration;
	double scrollspeed;
	t_symbol *file;
	t_symbol *snippets;
	t_symbol *dialect;
	t_jrgba colors[jc::RoleCount];
};

namespace jc {

constexpr double kPadY = 4;     /* Layout pad above the first and below the last row */
constexpr double kPadX = 6;     /* text inset from the gutter */
constexpr double kScrollW = 7;  /* scroll bar width */
constexpr int kPopupRows = 8;

/* joy_code.cpp */
t_joy_code *find_box(long id); /* null once freed */
void ensure_metrics(t_joy_code *x);
Geom geometry(t_joy_code *x, double w, double h);
Geom sync_layout(t_joy_code *x); /* layout updated to the last known size */
void view_size(t_joy_code *x, t_object *patcherview);
t_jrgba color(t_joy_code *x, int role, double alpha_mul = 1);
void redraw(t_joy_code *x);
void after_edit(t_joy_code *x);  /* text changed: clocks, dirty flag */
void reveal_caret(t_joy_code *x);
const std::vector<joy_code::SyntaxError> &syntax_errors(t_joy_code *x); /* cached per revision */
void evaluate(t_joy_code *x, joy_code::EvalMode mode);
bool complete_open(t_joy_code *x); /* true: popup open */
void complete_accept(t_joy_code *x);
void paste(t_joy_code *x);
void copy(t_joy_code *x, bool cut);
void menu_save(t_joy_code *x);
void menu_load(t_joy_code *x);
std::string home_dir();
int cells_between(const std::string &s, int a, int b);

/* joy_code_paint.cpp */
void paint(t_joy_code *x, t_object *patcherview);
void getdrawparams(t_joy_code *x, t_object *patcherview, t_jboxdrawparams *params);

/* joy_code_input.cpp */
long key(t_joy_code *x, t_object *patcherview, long keycode, long modifiers, long textcharacter);
void mousedown(t_joy_code *x, t_object *patcherview, t_pt pt, long modifiers);
void mousedrag(t_joy_code *x, t_object *patcherview, t_pt pt, long modifiers);
void mouseup(t_joy_code *x, t_object *patcherview, t_pt pt, long modifiers);
void mouseenter(t_joy_code *x, t_object *patcherview, t_pt pt, long modifiers);
void mousemove(t_joy_code *x, t_object *patcherview, t_pt pt, long modifiers);
void mouseleave(t_joy_code *x, t_object *patcherview, t_pt pt, long modifiers);
void mousewheel(t_joy_code *x, t_object *patcherview, t_pt pt, long modifiers, double dx, double dy);
void scroll_tick(t_joy_code *x);
long acceptsdrag(t_joy_code *x, t_object *drag, t_object *view);
void dropfile(t_joy_code *x, t_object *drag, void *arg);

} // namespace jc
