/* Blurt - instant auto-typer for Windows. Win32 only, no runtime deps. */
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <uxtheme.h>
#include <winhttp.h>
#include <shlobj.h>
#include <shellapi.h>
#include <strsafe.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <wctype.h>
#include <string.h>
#include <math.h>
#include <wincrypt.h>
/* Direct2D + DirectWrite flat C ABI. The Windows SDK's D2D/DW headers are
   C++-only for interface declarations, so declare the small COM subset used
   here directly (vtable slots verified against d2d1.h / dwrite.h); d2d1.h
   supplies the C-compatible value structs, enums and D2D1CreateFactory. */
#include <d2d1.h>

typedef IUnknown BlurtIU;
typedef struct BlurtD2DFactory BlurtD2DFactory;
typedef struct BlurtD2DRT BlurtD2DRT;
typedef struct BlurtD2DDCRT BlurtD2DDCRT;
typedef struct BlurtD2DBrush BlurtD2DBrush;
typedef struct BlurtDWFactory BlurtDWFactory;
typedef struct BlurtDWFormat BlurtDWFormat;
typedef struct BlurtDWLayout BlurtDWLayout;

struct BlurtD2DFactoryVtbl {
  BlurtIU *pad[16];
  HRESULT (WINAPI *CreateDCRenderTarget)(BlurtD2DFactory *,
      const D2D1_RENDER_TARGET_PROPERTIES *, BlurtD2DDCRT **);
  BlurtIU *pad2[3];
};
struct BlurtD2DFactory { const struct BlurtD2DFactoryVtbl *lpVtbl; };

struct BlurtD2DRTVtbl {
  BlurtIU *pad[8];
  HRESULT (WINAPI *CreateSolidColorBrush)(BlurtD2DRT *,
      const D2D1_COLOR_F *, const void *, BlurtD2DBrush **);
  BlurtIU *pad2[6];
  void (WINAPI *DrawLine)(BlurtD2DRT *, D2D1_POINT_2F, D2D1_POINT_2F,
      BlurtD2DBrush *, float, void *);
  void (WINAPI *DrawRectangle)(BlurtD2DRT *, const D2D1_RECT_F *,
      BlurtD2DBrush *, float, void *);
  void (WINAPI *FillRectangle)(BlurtD2DRT *, const D2D1_RECT_F *, BlurtD2DBrush *);
  void (WINAPI *DrawRoundedRectangle)(BlurtD2DRT *, const D2D1_ROUNDED_RECT *,
      BlurtD2DBrush *, float, void *);
  void (WINAPI *FillRoundedRectangle)(BlurtD2DRT *,
      const D2D1_ROUNDED_RECT *, BlurtD2DBrush *);
  void (WINAPI *DrawEllipse)(BlurtD2DRT *, const D2D1_ELLIPSE *,
      BlurtD2DBrush *, float, void *);
  void (WINAPI *FillEllipse)(BlurtD2DRT *, const D2D1_ELLIPSE *, BlurtD2DBrush *);
  BlurtIU *pad3[6];
  void (WINAPI *DrawTextLayout)(BlurtD2DRT *, D2D1_POINT_2F,
      BlurtDWLayout *, BlurtD2DBrush *, D2D1_DRAW_TEXT_OPTIONS);
  BlurtIU *pad4[3];
  void (WINAPI *SetAntialiasMode)(BlurtD2DRT *, D2D1_ANTIALIAS_MODE);
  BlurtIU *pad5[14];
  void (WINAPI *Clear)(BlurtD2DRT *, const D2D1_COLOR_F *);
  void (WINAPI *BeginDraw)(BlurtD2DRT *);
  HRESULT (WINAPI *EndDraw)(BlurtD2DRT *, D2D1_TAG *, D2D1_TAG *);
};
struct BlurtD2DRT { const struct BlurtD2DRTVtbl *lpVtbl; };

struct BlurtD2DDCRTVtbl {
  struct BlurtD2DRTVtbl rt;
  BlurtIU *pad[7];
  HRESULT (WINAPI *BindDC)(BlurtD2DDCRT *, HDC, const RECT *);
};
struct BlurtD2DDCRT { const struct BlurtD2DDCRTVtbl *lpVtbl; };

struct BlurtD2DBrushVtbl {
  BlurtIU *pad[8];
  void (WINAPI *SetColor)(BlurtD2DBrush *, const D2D1_COLOR_F *);
  BlurtIU *pad2[2];
};
struct BlurtD2DBrush { const struct BlurtD2DBrushVtbl *lpVtbl; };

typedef enum { DW_FACTORY_SHARED = 0 } DW_FACTORY_TYPE;
typedef enum { DW_WEIGHT_REGULAR = 400 } DW_WEIGHT;
typedef enum { DW_STYLE_NORMAL = 0 } DW_STYLE;
typedef enum { DW_STRETCH_NORMAL = 5 } DW_STRETCH;
typedef enum {
  DW_ALIGN_LEADING = 0, DW_ALIGN_TRAILING = 1, DW_ALIGN_CENTER = 2
} DW_ALIGN;
typedef enum {
  DW_PARA_NEAR = 0, DW_PARA_FAR = 1, DW_PARA_CENTER = 2
} DW_PARA;
typedef enum { DW_WRAP_NOWRAP = 2 } DW_WRAP;
typedef enum { DW_TRIM_CHARACTER = 1 } DW_TRIM_GRANULARITY;
typedef struct {
  DW_TRIM_GRANULARITY granularity;
  UINT32 delimiter;
  UINT32 delimiterCount;
} DW_TRIMMING;
typedef struct {
  float width, height, ascent, descent, lineGap;
  UINT32 lineCount;
} DW_TEXT_METRICS;

struct BlurtDWFormatVtbl {
  BlurtIU *pad[3];
  HRESULT (WINAPI *SetTextAlignment)(BlurtDWFormat *, DW_ALIGN);
  HRESULT (WINAPI *SetParagraphAlignment)(BlurtDWFormat *, DW_PARA);
  HRESULT (WINAPI *SetWordWrapping)(BlurtDWFormat *, DW_WRAP);
  BlurtIU *pad2[3];
  HRESULT (WINAPI *SetTrimming)(BlurtDWFormat *, const DW_TRIMMING *, BlurtIU *);
};
struct BlurtDWFormat { const struct BlurtDWFormatVtbl *lpVtbl; };

struct BlurtDWLayoutVtbl {
  BlurtIU *pad[61];
  void (WINAPI *Draw)(BlurtDWLayout *, void *, float, float, DWRITE_MEASURING_MODE);
  BlurtIU *pad2[1];
  HRESULT (WINAPI *GetMetrics)(BlurtDWLayout *, DW_TEXT_METRICS *);
};
struct BlurtDWLayout { const struct BlurtDWLayoutVtbl *lpVtbl; };

struct BlurtDWFactoryVtbl {
  BlurtIU *pad[15];
  HRESULT (WINAPI *CreateTextFormat)(BlurtDWFactory *, const WCHAR *, void *,
      DW_WEIGHT, DW_STYLE, DW_STRETCH, float, const WCHAR *, BlurtDWFormat **);
  BlurtIU *pad2[2];
  HRESULT (WINAPI *CreateTextLayout)(BlurtDWFactory *, const WCHAR *, UINT32,
      BlurtDWFormat *, float, float, BlurtDWLayout **);
};
struct BlurtDWFactory { const struct BlurtDWFactoryVtbl *lpVtbl; };

static const GUID BLURT_IID_DW_FACTORY = {
  0xb859ee5a, 0xd838, 0x4b5b, { 0xa2, 0xe8, 0x1a, 0xdc, 0x7d, 0x93, 0xdb, 0x48 }
};
extern HRESULT WINAPI DWriteCreateFactory(DW_FACTORY_TYPE, REFIID, BlurtIU **);

#define APP_NAME       L"Blurt"
#define APP_VERSION    L"v1.11.57"
#define GITHUB_URL     L"https://github.com/nawaf49/blurt"
#define CLASS_NAME     L"BlurtWindow"
#define CONFIRM_CLASS  L"BlurtConfirm"
#define POOL_POPUP_CLASS L"BlurtPoolPopup"
#define POOL_NAME_CLASS  L"BlurtPoolName"
#define CHOICE_POPUP_CLASS L"BlurtChoicePopup"
#define ABOUT_CLASS      L"BlurtAbout"
#define CLICKSEQ_CLASS   L"BlurtClickSeq"
#define WM_APP_PROGRESS (WM_APP + 1)
#define WM_APP_DONE     (WM_APP + 2)
#define WM_APP_ERROR    (WM_APP + 3)
#define WM_APP_UPDATE   (WM_APP + 4)
#define WM_APP_UP2DATE  (WM_APP + 5)
#define WM_APP_RUNINFO  (WM_APP + 6)
#define WM_APP_POOL_OK  (WM_APP + 10)
#define WM_APP_POOL_CANCEL (WM_APP + 11)
#define WM_APP_TRAY     (WM_APP + 14)
#define WM_APP_CLICKSTATUS (WM_APP + 15)
#define WM_APP_CLICKS_DONE (WM_APP + 16)
#define WM_APP_CLICKS_START (WM_APP + 17)

enum {
  ID_TEXT = 100, ID_PASTE, ID_COPY, ID_CLEAR, ID_LOOPS, ID_SECONDS,
  ID_INF, ID_EXPORT, ID_IMPORT, ID_PROGRESS, ID_UNIT, ID_GUTTER,
  ID_HOT_START, ID_HOT_STOP, ID_HOT_PAUSE, ID_HOT_RESUME, ID_POOL,
  ID_ORDER, ID_TYPING, ID_JITTER, ID_SHIFT_ENTER, ID_FOCUS,
  ID_CLICKS, ID_STOP_UNIT,
  ID_NAV_LEFT = 180, ID_NAV_UP, ID_NAV_DOWN, ID_NAV_RIGHT,
  ID_FIND = 200, ID_FIND_PREV, ID_FIND_NEXT, ID_FIND_CLOSE,
  ID_OPT_TRAY = 210, ID_OPT_AUTOSTOP = 213, ID_OPT_MINUTES, ID_OPT_MESSAGES, ID_OPT_STARTUP
};

#define HIST_MAX 40
#define PROFILES_VERSION  L"BLURTPROFILES4"
#define PROFILES_VERSION3 L"BLURTPROFILES3"
#define PROFILES_VERSION2 L"BLURTPROFILES2"
#define PROFILES_VERSION1 L"BLURTPROFILES1"
#define CLICK_MAX 32
#define CLICK_ROWS 7

enum {
  ID_TRAY_SHOW = 50001, ID_TRAY_START, ID_TRAY_PAUSE, ID_TRAY_RESUME,
  ID_TRAY_STOP, ID_TRAY_QUIT, ID_TRAY_POOL_BASE = 50100
};
enum { TONE_MUTED, TONE_OK, TONE_WARN, TONE_ERROR, TONE_BUSY };

/* Layered dark surfaces: bg -> edit -> panel -> panel2. Borders are subtle
   low-contrast 1px strokes; dividers sit even quieter than widget edges. */
static const COLORREF CLR_BG      = RGB(18, 20, 24);
static const COLORREF CLR_PANEL   = RGB(32, 36, 44);
static const COLORREF CLR_PANEL2  = RGB(41, 46, 56);
static const COLORREF CLR_EDIT    = RGB(24, 27, 33);
static const COLORREF CLR_BORDER  = RGB(62, 70, 84);
static const COLORREF CLR_DIVIDER = RGB(50, 57, 69);
static const COLORREF CLR_TEXT    = RGB(240, 242, 246);
static const COLORREF CLR_MUTED   = RGB(174, 182, 194);
static const COLORREF CLR_FAINT   = RGB(126, 135, 149);
static const COLORREF CLR_STATUS  = RGB(199, 207, 219);
static const COLORREF CLR_GUTTER_DIM = RGB(89, 98, 112);
static const COLORREF CLR_ACCENT_SOFT = RGB(32, 50, 80);
static const COLORREF CLR_ACCENT  = RGB(92, 139, 227);
static const COLORREF CLR_ACCENT_PRESS = RGB(76, 116, 198);
static const COLORREF CLR_BAR_BG  = RGB(14, 16, 20);
static const COLORREF CLR_DARK    = RGB(18, 20, 24);
static const COLORREF CLR_DANGER  = RGB(235, 106, 116);
static const COLORREF CLR_DANGER_BG = RGB(55, 30, 35);
static const COLORREF CLR_OK      = RGB(83, 197, 145);
static const COLORREF CLR_OK_SOFT = RGB(33, 80, 60);
static const COLORREF CLR_WARN    = RGB(222, 177, 96);
static const COLORREF CLR_WARN_SOFT = RGB(86, 65, 29);
static const COLORREF CLR_BUSY_SOFT = RGB(34, 70, 118);
static const COLORREF CLR_BANNER  = RGB(32, 37, 45);
static const COLORREF CLR_BANNER_EDGE = RGB(55, 64, 79);

static const wchar_t *UNIT_NAMES[6] = {
  L"Seconds", L"Minutes", L"Hours", L"Days", L"Months", L"Years"
};
static const double UNIT_SECONDS[6] = {
  1.0, 60.0, 3600.0, 86400.0, 2592000.0, 31536000.0
};

typedef struct {
  HWND hwnd, text, gutter, edit_loops, edit_seconds, chk_inf;
  HWND btn_paste, btn_copy, btn_clear, btn_export, btn_import, btn_pool;
  HWND btn_nav_left, btn_nav_up, btn_nav_down, btn_nav_right;
  HWND btn_hot_start, btn_hot_stop, btn_hot_pause, btn_hot_resume;
  HWND btn_order, btn_typing, chk_shift, chk_focus;
  HWND btn_clicks;
  HWND chk_tray, chk_autostop, chk_startup;
  HWND edit_stop_mins, edit_stop_msgs;
  HWND stop_unit;
  HWND find_edit, find_prev, find_next, find_close;
  HWND unit, unit_popup, order_popup, progress;
  HFONT f_title, f_sub, f_body, f_chip, f_button, f_mono, f_num;
  HBRUSH b_bg, b_panel, b_panel2, b_edit, b_accent, b_accent_soft,
      b_accent_press, b_danger_bg, b_chip, b_ok_soft, b_warn_soft,
      b_busy_soft;
  RECT rc_text, rc_gutter, rc_editor, rc_toolbar, rc_pool, rc_card, rc_msg, rc_hot;
  RECT rc_loops, rc_seconds, rc_unit, rc_inf, rc_order, rc_typing, rc_shift;
  RECT rc_focus, rc_clicks;
  RECT rc_tray, rc_autostop, rc_stop_mins, rc_stop_unit, rc_stop_msgs;
  RECT rc_hot_start, rc_hot_stop, rc_hot_pause, rc_hot_resume;
  RECT rc_msg_hint, rc_hot_hint, rc_hot_group, rc_hot_labels;
  RECT rc_nav_left, rc_nav_up, rc_nav_down, rc_nav_right;
  int hover_ctl;
  RECT rc_find, rc_find_edit, rc_find_prev, rc_find_next, rc_find_close;
  RECT rc_progress, rc_status, rc_header, rc_version, rc_boot;
  RECT rc_badge, rc_logo, rc_title, rc_stats;
  wchar_t stats_text[128];
  int dpi, base_dpi, typed, chars, words, lines;
  wchar_t status[256], state[48];
  int status_tone, state_tone;
  UINT hot_start_vk, hot_start_mods, hot_stop_vk, hot_stop_mods;
  UINT hot_pause_vk, hot_pause_mods, hot_resume_vk, hot_resume_mods;
  BOOL hot_start_ok, hot_stop_ok, hot_pause_ok, hot_resume_ok;
  wchar_t hot_start_label[64], hot_stop_label[64];
  wchar_t hot_pause_label[64], hot_resume_label[64];
  int capture, unit_index, unit_hover, stop_unit_hover;
  BOOL compact, progress_marquee, syncing_loops, syncing_stop;
  int progress_pos;
  int order_index, order_hover;
  BOOL order_popup_ready;
  BOOL paste_mode, jitter, shift_enter, autostart;
  BOOL find_open, applying_profile;
  BOOL focus_lock, focus_paused;
  BOOL click_active;
  DWORD focus_pid;
  BOOL tray, cue_sound, cue_flash;
  BOOL autostop_on;
  int autostop_mins, autostop_unit, autostop_msgs;
  wchar_t *hist[HIST_MAX], *redo[HIST_MAX], *hist_last;
  int hist_n, redo_n;
  BOOL hist_suspend;
  int nav_dir;
  BOOL nav_capture;
  DWORD nav_next_tick;
  int nav_stage;
  BOOL autostop_hit, quitting, tray_added;
  int run_pass, run_line_no, run_line_total, run_loops, active_line;
  volatile LONG64 run_sent;
  LONG64 session_msgs;
  LONG64 lifetime_sent;
  ULONGLONG lifetime_uptime_ms;
  int gutter_w;
  int gutter_entries;
  int gutter_active;
  HBITMAP gutter_cache;
  int gutter_cache_w, gutter_cache_h;
  int gutter_sig_first, gutter_sig_count, gutter_sig_active;
  int gutter_sig_w, gutter_sig_bar;
  HBITMAP pool_cache;
  int pool_cache_w, pool_cache_h, pool_cache_sel;
  wchar_t pool_cache_stats[80];
  wchar_t pool_cache_label[96];
  ULONGLONG session_active_ms, active_start;
  BOOL run_infinite;
  HANDLE thread, stop, resume;
  ULONGLONG run_start;
  BOOL running, paused, finite, inf_opt;
  HANDLE update_thread, update_stop, update_wake;
  wchar_t *update_path;
  volatile BOOL update_ready;
  volatile BOOL update_manual;
  int update_state;
  BOOL update_checking;
} App;

typedef struct {
  int x, y;
  int delay_ms;
  BOOL enabled;
} ClickStep;

typedef struct {
  int id;
  wchar_t *name;
  wchar_t *text;
  BOOL dirty;
  BOOL p_valid;
  int p_loops, p_unit, p_order;
  BOOL p_infinite, p_paste, p_jitter, p_shift_enter, p_focus_lock;
  BOOL p_autostop_on;
  int p_autostop_mins, p_autostop_unit, p_autostop_msgs;
  BOOL p_click_on;
  int p_click_unit, p_click_when, p_click_count;
  ClickStep p_clicks[CLICK_MAX];
  wchar_t p_seconds[32];
} Pool;

static App A;
static HANDLE app_mutex;
static BOOL unit_popup_ready;
static int unit_popup_kind;
static BOOL focus_to_unit;
static BOOL editor_scroll_shown = TRUE;
static int cleanup_ticks;
static ULONGLONG last_update_request;
static ULONGLONG last_update_poll;
static BOOL choice_popup_ready;
static int choice_kind, choice_hover;
static void close_choice_popup(void);
static BOOL confirm_result, confirm_active, modal_active;
static int confirm_hover, confirm_focus;
static RECT confirm_rc_cancel, confirm_rc_clear;
static wchar_t confirm_title[96], confirm_body[320], confirm_accept[32];
static BOOL confirm_danger;

/* Hover tooltips removed intentionally (usage details live in README). */

static Pool *g_pools;
static int g_pool_count, g_pool_cap, g_pool_index, g_next_pool_id = 1;
static BOOL pool_loading, pool_dirty;
static HWND pool_popup;
static BOOL pool_popup_ready;
static int pool_hover = -1, pool_action, pool_scroll;
static int pool_visible_rows, pool_row_h, pool_footer_y;

static HWND pool_name_dialog, pool_name_edit;
static BOOL pool_name_ok, pool_name_error;
static wchar_t pool_name_title[64], pool_name_initial[64];
static wchar_t pool_name_value[64];
static wchar_t pool_name_error_msg[96];
static int pool_name_exclude, pool_name_hover;
static RECT pool_name_edit_rc, pool_name_ok_rc, pool_name_cancel_rc;

static HWND about_popup;
static BOOL about_ready;
static int about_hover;
static RECT about_rc_check, about_rc_close;

/* ---------- coordinate click sequence ---------- */
static ClickStep g_clicks[CLICK_MAX];
static int g_click_count;
static BOOL g_click_on;
static int g_click_unit; /* 0 = milliseconds, 1 = seconds */
static int g_click_when; /* 0 = before run, 1 = each loop, 2 = each message */

static HWND click_popup, click_x_edit, click_y_edit, click_delay_edit;
static BOOL click_ready, click_capture_armed, click_capture_down;
static int click_sel = -1, hot_id = -1, click_scroll;
static BOOL click_tracking;
static wchar_t click_notice[160];
static int click_notice_tone;
static RECT click_rc_list, click_rc_enable, click_rc_capture, click_rc_unit;
static RECT click_rc_x, click_rc_y, click_rc_delay;
static RECT click_rc_add, click_rc_apply, click_rc_up, click_rc_down, click_rc_del;
static RECT click_rc_when[3], click_rc_when_label;
static RECT click_rc_done;
static RECT click_row_rc[CLICK_ROWS];

static DWORD g_hot_err[4];
static UINT g_tray_id = 1;
static HWND g_tray_prev;
static BOOL g_tray_start;

static void maybe_apply_update(void);
static BOOL same_file_sha256(const wchar_t *a, const wchar_t *b);
static BOOL request_update_check(void);
static void pool_touch(void);
static void pools_save(void);
static void refresh_pool_label(void);
static void close_pool_popup(void);
static void save_settings(void);
static void close_choice_popup(void);
static void close_unit_popup(void);
static void options_commit(void);
static void close_about_popup(void);
static void open_about_popup(void);
static void toggle_about_popup(void);
static void about_invalidate(void);
static void close_click_popup(void);
static void open_click_popup(void);
static void refresh_click_label(void);
static LRESULT CALLBACK hover_btn_proc(HWND hwnd, UINT msg, WPARAM wp,
    LPARAM lp, UINT_PTR id, DWORD_PTR ref);
static void session_stats_text(wchar_t *buf, int cch);
static ULONGLONG session_active_now(void);
static void layout(void);
static void set_rect(RECT *r, int l, int t, int right, int bottom);
static void compute_counts(void);
static int active_logical_entry(void);
static void tray_sync(void);
static void tray_balloon(const wchar_t *title, const wchar_t *text, int kind);
static void cue_event(int kind, const wchar_t *title, const wchar_t *text);
static void run_guard_tick(void);
static void history_reset(void);
static void history_capture(void);
static void history_schedule(void);
static BOOL history_undo(void);
static BOOL history_redo(void);
static void snapshot_write(const wchar_t *reason, const wchar_t *text);
static void find_open_bar(void);
static void find_close_bar(void);
static void find_do(int direction);
static LRESULT CALLBACK editor_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
    UINT_PTR id, DWORD_PTR ref);
static LRESULT CALLBACK find_edit_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
    UINT_PTR id, DWORD_PTR ref);
static void profile_store(Pool *p);
static void profile_apply(Pool *p);
static void profiles_save(void);
static void profiles_load(void);
static void hotkey_report(void);
static int read_int(HWND h, int fallback, int lo, int hi);
static void start_typing(void);
static void stop_typing(void);
static void pause_typing(void);
static void resume_typing(void);
static void pool_switch(int index, BOOL announce);
static BOOL is_our_window(HWND h);

static int S(int v) { return MulDiv(v, A.dpi, 96); }

/* One DPI-aware font spec for the whole UI: regular 400 on controls/editor,
   restrained medium 500 only on primary status and headers. Grayscale AA only
   avoids ClearType subpixel color fringing on dark surfaces and offscreen
   cached labels (Message Pool stats / lifetime telemetry). */
#define BLURT_FONT_FACE    L"Segoe UI"
#define BLURT_WEIGHT_REG   FW_NORMAL /* 400: every UI label, button, editor and header */

static HFONT make_font(int pt, int weight) {
  return CreateFontW(-MulDiv(pt, A.dpi, 72), 0, 0, 0, weight, 0, 0, 0,
      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
      ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, BLURT_FONT_FACE);
}

/* ---------- Direct2D + DirectWrite renderer ----------
   One D2D DC render target draws every card, button, dropdown, checkbox,
   Click steps row and status pill with per-primitive grayscale AA geometry.
   A single 0.5f-inset stroke and unified corner radii (10px cards, 6px
   controls, 4px checkboxes, capsule pill) avoid corner clipping/double lines.
   DirectWrite renders every label and editor/gutter glyph once at explicit
   regular weight 400 (no ClearType fringing, no duplicate draw pass). */

#define BLURT_CLR_NONE 0xFFFFFFFFu

static BlurtD2DFactory *g_d2d_factory = NULL;
static BlurtDWFactory *g_dw_factory = NULL;
static BlurtD2DDCRT *g_d2d_rt = NULL;
static BlurtD2DBrush *g_d2d_brush = NULL;
static BlurtDWFormat *g_dw_fmt[3] = { NULL, NULL, NULL }; /* 9, 10, 12 pt */
static HDC g_d2d_dc = NULL;
static BOOL g_d2d_drawing = FALSE;

static void d2_shutdown(void) {
  if (g_d2d_drawing) {
    g_d2d_rt->lpVtbl->rt.EndDraw((BlurtD2DRT *)g_d2d_rt, NULL, NULL);
    g_d2d_drawing = FALSE;
  }
  for (int i = 0; i < 3; i++) {
    if (g_dw_fmt[i]) {
      ((BlurtIU *)g_dw_fmt[i])->lpVtbl->Release((BlurtIU *)g_dw_fmt[i]);
      g_dw_fmt[i] = NULL;
    }
  }
  if (g_d2d_brush) {
    ((BlurtIU *)g_d2d_brush)->lpVtbl->Release((BlurtIU *)g_d2d_brush);
    g_d2d_brush = NULL;
  }
  if (g_d2d_rt) {
    ((BlurtIU *)g_d2d_rt)->lpVtbl->Release((BlurtIU *)g_d2d_rt);
    g_d2d_rt = NULL;
  }
  if (g_dw_factory) {
    ((BlurtIU *)g_dw_factory)->lpVtbl->Release((BlurtIU *)g_dw_factory);
    g_dw_factory = NULL;
  }
  if (g_d2d_factory) {
    ((BlurtIU *)g_d2d_factory)->lpVtbl->Release((BlurtIU *)g_d2d_factory);
    g_d2d_factory = NULL;
  }
  g_d2d_dc = NULL;
}

static BOOL d2_startup(void) {
  if (g_d2d_rt) return TRUE;
  if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
      &IID_ID2D1Factory, NULL, (void **)&g_d2d_factory))) return FALSE;
  if (FAILED(DWriteCreateFactory(DW_FACTORY_SHARED, &BLURT_IID_DW_FACTORY,
      (BlurtIU **)&g_dw_factory))) { d2_shutdown(); return FALSE; }
  /* 96 DIP/inch maps our already DPI-scaled pixel layout 1:1 to device pixels. */
  D2D1_RENDER_TARGET_PROPERTIES props;
  ZeroMemory(&props, sizeof(props));
  props.dpiX = 96.0f;
  props.dpiY = 96.0f;
  props.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
  props.pixelFormat.alphaMode = D2D1_ALPHA_MODE_IGNORE;
  if (FAILED(g_d2d_factory->lpVtbl->CreateDCRenderTarget(
      g_d2d_factory, &props, &g_d2d_rt))) { d2_shutdown(); return FALSE; }
  D2D1_COLOR_F black = { 0, 0, 0, 1 };
  if (FAILED(g_d2d_rt->lpVtbl->rt.CreateSolidColorBrush(
      (BlurtD2DRT *)g_d2d_rt, &black, NULL, &g_d2d_brush))) {
    d2_shutdown(); return FALSE;
  }
  int pts[3] = { 9, 10, 12 };
  for (int i = 0; i < 3; i++) {
    float px = (float)MulDiv(pts[i], A.dpi, 72);
    if (FAILED(g_dw_factory->lpVtbl->CreateTextFormat(g_dw_factory,
        L"Segoe UI", NULL, DW_WEIGHT_REGULAR, DW_STYLE_NORMAL,
        DW_STRETCH_NORMAL, px, L"en-US", &g_dw_fmt[i]))) {
      d2_shutdown(); return FALSE;
    }
    g_dw_fmt[i]->lpVtbl->SetWordWrapping(g_dw_fmt[i], DW_WRAP_NOWRAP);
  }
  return TRUE;
}

static void d2_rebuild_fonts(void) {
  for (int i = 0; i < 3; i++) {
    if (g_dw_fmt[i]) {
      ((BlurtIU *)g_dw_fmt[i])->lpVtbl->Release((BlurtIU *)g_dw_fmt[i]);
      g_dw_fmt[i] = NULL;
    }
  }
  int pts[3] = { 9, 10, 12 };
  for (int i = 0; i < 3; i++) {
    float px = (float)MulDiv(pts[i], A.dpi, 72);
    if (SUCCEEDED(g_dw_factory->lpVtbl->CreateTextFormat(g_dw_factory,
        L"Segoe UI", NULL, DW_WEIGHT_REGULAR, DW_STYLE_NORMAL,
        DW_STRETCH_NORMAL, px, L"en-US", &g_dw_fmt[i])))
      g_dw_fmt[i]->lpVtbl->SetWordWrapping(g_dw_fmt[i], DW_WRAP_NOWRAP);
  }
}

static D2D1_COLOR_F d2_color(COLORREF c) {
  D2D1_COLOR_F col;
  col.r = (float)GetRValue(c) / 255.0f;
  col.g = (float)GetGValue(c) / 255.0f;
  col.b = (float)GetBValue(c) / 255.0f;
  col.a = 1.0f;
  return col;
}

static BlurtD2DBrush *d2_brush(COLORREF c) {
  D2D1_COLOR_F col = d2_color(c);
  g_d2d_brush->lpVtbl->SetColor(g_d2d_brush, &col);
  return g_d2d_brush;
}

static void d2_end(void) {
  if (!g_d2d_drawing || !g_d2d_rt) return;
  g_d2d_rt->lpVtbl->rt.EndDraw((BlurtD2DRT *)g_d2d_rt, NULL, NULL);
  g_d2d_drawing = FALSE;
  g_d2d_dc = NULL;
}

/* Begin one D2D pass bound to dc. Every paint entry point calls d2_begin()
   up front and d2_end() on exit so recycled HDC values never alias a stale
   render-target binding (including offscreen cached-bitmap memory DCs). */
static void d2_begin(HDC dc) {
  if (!g_d2d_rt || !dc) return;
  if (g_d2d_drawing) d2_end();
  RECT rc;
  HWND w = WindowFromDC(dc);
  if (w && GetClientRect(w, &rc) && rc.right > 0 && rc.bottom > 0) {
    /* Window DC: client pixel coordinates; BeginPaint's clip region applies. */
  } else {
    BITMAP bm;
    HGDIOBJ obj = GetCurrentObject(dc, OBJ_BITMAP);
    if (obj && GetObjectW(obj, sizeof(bm), &bm) == sizeof(bm) &&
        bm.bmWidth > 0 && bm.bmHeight > 0) {
      SetRect(&rc, 0, 0, bm.bmWidth, bm.bmHeight > 0 ? bm.bmHeight : -bm.bmHeight);
    } else {
      GetClipBox(dc, &rc);
    }
  }
  if (rc.right <= rc.left || rc.bottom <= rc.top) return;
  if (FAILED(g_d2d_rt->lpVtbl->BindDC(g_d2d_rt, dc, &rc))) return;
  g_d2d_rt->lpVtbl->rt.SetAntialiasMode((BlurtD2DRT *)g_d2d_rt,
      D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
  g_d2d_rt->lpVtbl->rt.BeginDraw((BlurtD2DRT *)g_d2d_rt);
  g_d2d_drawing = TRUE;
  g_d2d_dc = dc;
}

static BOOL d2_start(HDC dc) {
  if (!g_d2d_drawing || g_d2d_dc != dc) d2_begin(dc);
  return g_d2d_drawing && g_d2d_dc == dc;
}

static int radius_card(void) { return S(10); }
static int radius_ctrl(void) { return S(6); }

static void d2_fill_rect(HDC dc, const D2D1_RECT_F *r, COLORREF c) {
  if (!d2_start(dc)) return;
  g_d2d_rt->lpVtbl->rt.FillRectangle((BlurtD2DRT *)g_d2d_rt, r, d2_brush(c));
}

static void fill_rect(HDC dc, RECT r, HBRUSH b) {
  LOGBRUSH lb;
  if (r.right <= r.left || r.bottom <= r.top) return;
  COLORREF c = (b && GetObjectW(b, sizeof(lb), &lb) == sizeof(lb))
      ? lb.lbColor : CLR_PANEL;
  D2D1_RECT_F dr = { (float)r.left, (float)r.top,
                     (float)r.right, (float)r.bottom };
  d2_fill_rect(dc, &dr, c);
}

static void hline(HDC dc, int x, int y, int width, COLORREF color) {
  if (width <= 0) return;
  D2D1_RECT_F r = { (float)x, (float)y, (float)(x + width), (float)(y + 1) };
  d2_fill_rect(dc, &r, color);
}

static void vline(HDC dc, int x, int y, int height, COLORREF color) {
  if (height <= 0) return;
  D2D1_RECT_F r = { (float)x, (float)y, (float)(x + 1), (float)(y + height) };
  d2_fill_rect(dc, &r, color);
}

/* Rounded geometry with a 0.5f-inset 1px stroke. radius < 0 = full capsule. */
static void aa_widget(HDC dc, RECT r, int radius, COLORREF backdrop,
    COLORREF fill, COLORREF edge) {
  (void)backdrop;
  int w = r.right - r.left, h = r.bottom - r.top;
  if (w <= 0 || h <= 0 || !d2_start(dc)) return;
  float x = (float)r.left, y = (float)r.top;
  float fw = (float)w, fh = (float)h;
  float rad = radius < 0 ? (fw < fh ? fw : fh) / 2.0f : (float)radius;
  if (rad > fw / 2.0f) rad = fw / 2.0f;
  if (rad > fh / 2.0f) rad = fh / 2.0f;
  if (rad < 0.0f) rad = 0.0f;
  BlurtD2DRT *rt = (BlurtD2DRT *)g_d2d_rt;
  if (fill != BLURT_CLR_NONE) {
    D2D1_ROUNDED_RECT rr;
    rr.rect.left = x; rr.rect.top = y;
    rr.rect.right = x + fw; rr.rect.bottom = y + fh;
    rr.radiusX = rad; rr.radiusY = rad;
    rt->lpVtbl->FillRoundedRectangle(rt, &rr, d2_brush(fill));
  }
  if (edge != BLURT_CLR_NONE && edge != fill) {
    D2D1_ROUNDED_RECT sr;
    sr.rect.left = x + 0.5f; sr.rect.top = y + 0.5f;
    sr.rect.right = x + fw - 0.5f; sr.rect.bottom = y + fh - 0.5f;
    float srad = rad > 0.5f ? rad - 0.5f : 0.0f;
    sr.radiusX = srad; sr.radiusY = srad;
    rt->lpVtbl->DrawRoundedRectangle(rt, &sr, d2_brush(edge), 1.0f, NULL);
  }
}

static void aa_border(HDC dc, RECT r, int radius, COLORREF edge) {
  aa_widget(dc, r, radius, BLURT_CLR_NONE, BLURT_CLR_NONE, edge);
}

static void d2_line(HDC dc, int x1, int y1, int x2, int y2,
    COLORREF color, float width) {
  if (!d2_start(dc)) return;
  float off = (width <= 1.01f) ? 0.5f : 0.0f;
  D2D1_POINT_2F a = { (float)x1 + off, (float)y1 + off };
  D2D1_POINT_2F b = { (float)x2 + off, (float)y2 + off };
  ((BlurtD2DRT *)g_d2d_rt)->lpVtbl->DrawLine((BlurtD2DRT *)g_d2d_rt,
      a, b, d2_brush(color), width, NULL);
}

static void d2_lines(HDC dc, const POINT *pts, int count,
    COLORREF color, float width) {
  if (!pts || count < 2 || !d2_start(dc)) return;
  BlurtD2DRT *rt = (BlurtD2DRT *)g_d2d_rt;
  BlurtD2DBrush *br = d2_brush(color);
  for (int i = 0; i + 1 < count; i++) {
    D2D1_POINT_2F a = { (float)pts[i].x, (float)pts[i].y };
    D2D1_POINT_2F b = { (float)pts[i + 1].x, (float)pts[i + 1].y };
    rt->lpVtbl->DrawLine(rt, a, b, br, width, NULL);
  }
}

static void d2_round_outline(HDC dc, RECT r, int radius,
    COLORREF color, float width) {
  int w = r.right - r.left, h = r.bottom - r.top;
  if (w <= 0 || h <= 0 || !d2_start(dc)) return;
  float rad = radius > 0 ? (float)radius - 0.5f : 0.0f;
  if (rad > (w - 1.0f) / 2.0f) rad = (w - 1.0f) / 2.0f;
  if (rad > (h - 1.0f) / 2.0f) rad = (h - 1.0f) / 2.0f;
  if (rad < 0.0f) rad = 0.0f;
  D2D1_ROUNDED_RECT rr;
  rr.rect.left = (float)r.left + 0.5f;
  rr.rect.top = (float)r.top + 0.5f;
  rr.rect.right = (float)r.right - 0.5f;
  rr.rect.bottom = (float)r.bottom - 0.5f;
  rr.radiusX = rad; rr.radiusY = rad;
  ((BlurtD2DRT *)g_d2d_rt)->lpVtbl->DrawRoundedRectangle(
      (BlurtD2DRT *)g_d2d_rt, &rr, d2_brush(color), width, NULL);
}

static BlurtDWFormat *d2_font_for(HFONT f) {
  if (f == A.f_title) return g_dw_fmt[2];  /* 12 pt */
  if (f == A.f_sub || f == A.f_chip) return g_dw_fmt[0]; /* 9 pt */
  return g_dw_fmt[1];                      /* 10 pt controls/editor */
}

/* Single-pass DirectWrite text draw; no GDI DrawText fallback or double draw. */
static void draw_str(HDC dc, const wchar_t *s, RECT r, HFONT f, COLORREF c, UINT flags) {
  if (!s || !s[0] || r.right <= r.left || r.bottom <= r.top) return;
  if (!g_dw_factory || !d2_start(dc)) return;
  BlurtDWFormat *fmt = d2_font_for(f);
  if (!fmt) return;
  float w = (float)(r.right - r.left), h = (float)(r.bottom - r.top);
  BlurtDWLayout *lay = NULL;
  if (FAILED(g_dw_factory->lpVtbl->CreateTextLayout(
      g_dw_factory, s, (UINT32)wcslen(s), fmt, w, h, &lay)) || !lay) return;
  BlurtDWFormat *lf = (BlurtDWFormat *)lay;
  DW_ALIGN align = (flags & DT_CENTER) ? DW_ALIGN_CENTER
      : ((flags & DT_RIGHT) ? DW_ALIGN_TRAILING : DW_ALIGN_LEADING);
  DW_PARA para = (flags & DT_VCENTER) ? DW_PARA_CENTER : DW_PARA_NEAR;
  lf->lpVtbl->SetTextAlignment(lf, align);
  lf->lpVtbl->SetParagraphAlignment(lf, para);
  if (flags & DT_END_ELLIPSIS) {
    DW_TRIMMING trim = { DW_TRIM_CHARACTER, 0, 0 };
    lf->lpVtbl->SetTrimming(lf, &trim, NULL);
  }
  D2D1_POINT_2F origin = { (float)r.left, (float)r.top };
  ((BlurtD2DRT *)g_d2d_rt)->lpVtbl->DrawTextLayout(
      (BlurtD2DRT *)g_d2d_rt, origin, lay, d2_brush(c),
      D2D1_DRAW_TEXT_OPTIONS_CLIP);
  ((BlurtIU *)lay)->lpVtbl->Release((BlurtIU *)lay);
}

/* Draw an arbitrary substring at an exact pixel origin (editor rows, etc.). */
static void d2_draw_span(HDC dc, const wchar_t *s, int len,
    int x, int y, int w, int h, COLORREF c) {
  if (!s || len <= 0 || w <= 0 || h <= 0 || !g_dw_factory || !d2_start(dc)) return;
  BlurtDWLayout *lay = NULL;
  if (FAILED(g_dw_factory->lpVtbl->CreateTextLayout(g_dw_factory, s,
      (UINT32)len, g_dw_fmt[1], (float)w, (float)h, &lay)) || !lay) return;
  BlurtDWFormat *lf = (BlurtDWFormat *)lay;
  DW_TRIMMING trim = { DW_TRIM_CHARACTER, 0, 0 };
  lf->lpVtbl->SetTrimming(lf, &trim, NULL);
  D2D1_POINT_2F origin = { (float)x, (float)y };
  ((BlurtD2DRT *)g_d2d_rt)->lpVtbl->DrawTextLayout(
      (BlurtD2DRT *)g_d2d_rt, origin, lay, d2_brush(c),
      D2D1_DRAW_TEXT_OPTIONS_CLIP);
  ((BlurtIU *)lay)->lpVtbl->Release((BlurtIU *)lay);
}

static int text_w(HDC dc, HFONT f, const wchar_t *s) {
  (void)dc;
  if (!g_dw_factory || !s || !s[0]) return 0;
  BlurtDWFormat *fmt = d2_font_for(f);
  if (!fmt) return 0;
  BlurtDWLayout *lay = NULL;
  if (FAILED(g_dw_factory->lpVtbl->CreateTextLayout(
      g_dw_factory, s, (UINT32)wcslen(s), fmt, 100000.0f, 1000.0f, &lay)) || !lay)
    return 0;
  DW_TEXT_METRICS m;
  int w = 0;
  if (SUCCEEDED(lay->lpVtbl->GetMetrics(lay, &m)))
    w = (int)(m.width + 0.5f);
  ((BlurtIU *)lay)->lpVtbl->Release((BlurtIU *)lay);
  return w;
}

static COLORREF tone_color(int tone) {
  if (tone == TONE_OK) return CLR_OK;
  if (tone == TONE_WARN) return CLR_WARN;
  if (tone == TONE_ERROR) return CLR_DANGER;
  if (tone == TONE_BUSY) return CLR_ACCENT;
  return CLR_MUTED;
}

/* Blend two colors: percent 0 gives a, 100 gives b. */
static COLORREF mix_color(COLORREF a, COLORREF b, int percent) {
  int r = (GetRValue(a) * (100 - percent) + GetRValue(b) * percent) / 100;
  int g = (GetGValue(a) * (100 - percent) + GetGValue(b) * percent) / 100;
  int bl = (GetBValue(a) * (100 - percent) + GetBValue(b) * percent) / 100;
  return RGB(r, g, bl);
}

/* Inset control sitting on a panel surface. */
static void round_panel(HDC dc, RECT r, int radius, COLORREF fill,
    COLORREF edge) {
  aa_widget(dc, r, radius, CLR_PANEL, fill, edge);
}

/* Idle/state pill: full-capsule AA surface with an inset 0.5f 1px stroke. */
static void pill_capsule(HDC dc, RECT r, COLORREF fill, COLORREF edge) {
  aa_widget(dc, r, -1, CLR_BG, fill, edge);
}

static void fill_circle(HDC dc, RECT r, COLORREF color) {
  int w = r.right - r.left, h = r.bottom - r.top;
  if (w <= 0 || h <= 0 || !d2_start(dc)) return;
  D2D1_ELLIPSE e;
  e.point.x = (float)r.left + w / 2.0f;
  e.point.y = (float)r.top + h / 2.0f;
  e.radiusX = w / 2.0f;
  e.radiusY = h / 2.0f;
  ((BlurtD2DRT *)g_d2d_rt)->lpVtbl->FillEllipse(
      (BlurtD2DRT *)g_d2d_rt, &e, d2_brush(color));
}

static COLORREF status_color(int tone) {
  return tone == TONE_MUTED ? CLR_STATUS : tone_color(tone);
}

static void fmt_int(long long n, wchar_t *out, size_t cch) {
  wchar_t raw[32];
  StringCchPrintfW(raw, 32, L"%lld", n);
  int len = (int)wcslen(raw), j = 0;
  for (int i = 0; i < len && j < (int)cch - 1; i++) {
    if (i > 0 && (len - i) % 3 == 0) out[j++] = L',';
    out[j++] = raw[i];
  }
  out[j] = 0;
}

static void key_name(UINT mods, UINT vk, wchar_t *out, size_t cch) {
  wchar_t key[32];
  if (vk >= VK_F1 && vk <= VK_F24) {
    StringCchPrintfW(key, 32, L"F%u", vk - VK_F1 + 1);
  } else if ((vk >= L'A' && vk <= L'Z') || (vk >= L'0' && vk <= L'9')) {
    key[0] = (wchar_t)vk;
    key[1] = 0;
  } else {
    switch (vk) {
      case VK_SPACE:      StringCchCopyW(key, 32, L"Space"); break;
      case VK_RETURN:     StringCchCopyW(key, 32, L"Enter"); break;
      case VK_TAB:        StringCchCopyW(key, 32, L"Tab"); break;
      case VK_ESCAPE:     StringCchCopyW(key, 32, L"Esc"); break;
      case VK_BACK:       StringCchCopyW(key, 32, L"Backspace"); break;
      case VK_INSERT:     StringCchCopyW(key, 32, L"Insert"); break;
      case VK_DELETE:     StringCchCopyW(key, 32, L"Delete"); break;
      case VK_HOME:       StringCchCopyW(key, 32, L"Home"); break;
      case VK_END:        StringCchCopyW(key, 32, L"End"); break;
      case VK_PRIOR:      StringCchCopyW(key, 32, L"PgUp"); break;
      case VK_NEXT:       StringCchCopyW(key, 32, L"PgDn"); break;
      case VK_UP:         StringCchCopyW(key, 32, L"Up"); break;
      case VK_DOWN:       StringCchCopyW(key, 32, L"Down"); break;
      case VK_LEFT:       StringCchCopyW(key, 32, L"Left"); break;
      case VK_RIGHT:      StringCchCopyW(key, 32, L"Right"); break;
      case VK_OEM_PLUS:   StringCchCopyW(key, 32, L"+"); break;
      case VK_OEM_MINUS:  StringCchCopyW(key, 32, L"-"); break;
      case VK_OEM_COMMA:  StringCchCopyW(key, 32, L","); break;
      case VK_OEM_PERIOD: StringCchCopyW(key, 32, L"."); break;
      default:            StringCchPrintfW(key, 32, L"Key-%02X", vk); break;
    }
  }
  out[0] = 0;
  if (mods & MOD_CONTROL) StringCchCatW(out, cch, L"Ctrl+");
  if (mods & MOD_SHIFT) StringCchCatW(out, cch, L"Shift+");
  if (mods & MOD_ALT) StringCchCatW(out, cch, L"Alt+");
  StringCchCatW(out, cch, key);
}

static ULONGLONG delay_ms(void) {
  wchar_t buf[128];
  double n;
  GetWindowTextW(A.edit_seconds, buf, 128);
  n = _wtof(buf);
  if (!(n > 0)) return 0;
  if (A.unit_index < 0) A.unit_index = 0;
  if (A.unit_index > 5) A.unit_index = 5;
  n *= UNIT_SECONDS[A.unit_index];
  if (!(n > 0)) return 0;
  if (n > 9.0e15) n = 9.0e15;
  return (ULONGLONG)(n * 1000.0);
}

/* ---------- clipboard ---------- */
static BOOL clip_open(void) {
  for (int i = 0; i < 15; i++) {
    if (OpenClipboard(NULL)) return TRUE;
    Sleep(20);
  }
  return FALSE;
}

static wchar_t *clip_get(void) {
  wchar_t *out = NULL;
  if (!clip_open()) return NULL;
  HANDLE h = GetClipboardData(CF_UNICODETEXT);
  if (h) {
    const wchar_t *p = GlobalLock(h);
    if (p) {
      size_t n = wcslen(p);
      out = malloc((n + 1) * sizeof(wchar_t));
      if (out) StringCchCopyW(out, n + 1, p);
      GlobalUnlock(h);
    }
  }
  CloseClipboard();
  return out;
}

static BOOL clip_set(const wchar_t *text) {
  size_t bytes = (wcslen(text) + 1) * sizeof(wchar_t);
  HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, bytes);
  if (!h) return FALSE;
  void *p = GlobalLock(h);
  if (!p) { GlobalFree(h); return FALSE; }
  memcpy(p, text, bytes);
  GlobalUnlock(h);
  if (!clip_open()) { GlobalFree(h); return FALSE; }
  EmptyClipboard();
  if (!SetClipboardData(CF_UNICODETEXT, h)) { GlobalFree(h); CloseClipboard(); return FALSE; }
  CloseClipboard();
  return TRUE;
}

/* ---------- files ---------- */
static void config_dir(wchar_t *dir, size_t cch) {
  wchar_t base[MAX_PATH];
  if (!GetEnvironmentVariableW(L"APPDATA", base, MAX_PATH)) StringCchCopyW(base, MAX_PATH, L".");
  StringCchPrintfW(dir, cch, L"%s\\Blurt", base);
  CreateDirectoryW(dir, NULL);
}

static void config_path(wchar_t *out, size_t cch, const wchar_t *name) {
  wchar_t dir[MAX_PATH];
  config_dir(dir, MAX_PATH);
  StringCchPrintfW(out, cch, L"%s\\%s", dir, name);
}

/* ---------- shell integration ---------- */
#define AUTOSTART_KEY L"Software\\Microsoft\\Windows\\CurrentVersion\\Run"

static void exe_path(wchar_t *out, int cch) {
  if (!GetModuleFileNameW(NULL, out, cch)) out[0] = 0;
}

static BOOL autostart_read(wchar_t *value, int cch) {
  HKEY k;
  if (RegOpenKeyExW(HKEY_CURRENT_USER, AUTOSTART_KEY, 0, KEY_QUERY_VALUE, &k)
      != ERROR_SUCCESS)
    return FALSE;
  wchar_t buf[1024];
  DWORD size = sizeof(buf), type = 0;
  BOOL ok = RegQueryValueExW(k, APP_NAME, NULL, &type, (BYTE *)buf, &size)
                == ERROR_SUCCESS &&
            (type == REG_SZ || type == REG_EXPAND_SZ);
  RegCloseKey(k);
  if (ok) {
    buf[1023] = 0;
    if (value && cch > 0) StringCchCopyW(value, cch, buf);
  }
  return ok;
}

static BOOL autostart_apply(BOOL on) {
  HKEY k;
  if (RegCreateKeyExW(HKEY_CURRENT_USER, AUTOSTART_KEY, 0, NULL, 0,
        KEY_SET_VALUE, NULL, &k, NULL) != ERROR_SUCCESS)
    return FALSE;
  BOOL ok;
  if (on) {
    wchar_t exe[MAX_PATH], val[MAX_PATH + 8];
    exe_path(exe, MAX_PATH);
    StringCchPrintfW(val, MAX_PATH + 8, L"\"%s\"", exe);
    ok = RegSetValueExW(k, APP_NAME, 0, REG_SZ, (const BYTE *)val,
        (DWORD)((wcslen(val) + 1) * sizeof(wchar_t))) == ERROR_SUCCESS;
  } else {
    LONG rc = RegDeleteValueW(k, APP_NAME);
    ok = rc == ERROR_SUCCESS || rc == ERROR_FILE_NOT_FOUND;
  }
  RegCloseKey(k);
  return ok;
}

/* Enabled if the Run value exists; rewrite it when the exe has moved. */
static BOOL autostart_sync(void) {
  wchar_t cur[1024];
  if (!autostart_read(cur, 1024)) return FALSE;
  wchar_t exe[MAX_PATH], want[MAX_PATH + 8];
  exe_path(exe, MAX_PATH);
  StringCchPrintfW(want, MAX_PATH + 8, L"\"%s\"", exe);
  if (_wcsicmp(cur, want) != 0) autostart_apply(TRUE);
  return TRUE;
}

static BOOL shortcut_matches(const wchar_t *path, const wchar_t *target) {
  IShellLinkW *sl = NULL;
  IPersistFile *pf = NULL;
  BOOL same = FALSE;
  if (FAILED(CoCreateInstance(&CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
        &IID_IShellLinkW, (void **)&sl)))
    return FALSE;
  if (SUCCEEDED(sl->lpVtbl->QueryInterface(sl, &IID_IPersistFile, (void **)&pf))) {
    if (SUCCEEDED(pf->lpVtbl->Load(pf, path, STGM_READ))) {
      wchar_t cur[MAX_PATH];
      WIN32_FIND_DATAW fd;
      if (SUCCEEDED(sl->lpVtbl->GetPath(sl, cur, MAX_PATH, &fd, SLGP_RAWPATH)) &&
          _wcsicmp(cur, target) == 0)
        same = TRUE;
    }
    pf->lpVtbl->Release(pf);
  }
  sl->lpVtbl->Release(sl);
  return same;
}

static BOOL shortcut_write(const wchar_t *path, const wchar_t *target,
    const wchar_t *workdir) {
  IShellLinkW *sl = NULL;
  IPersistFile *pf = NULL;
  BOOL ok = FALSE;
  if (FAILED(CoCreateInstance(&CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
        &IID_IShellLinkW, (void **)&sl)))
    return FALSE;
  sl->lpVtbl->SetPath(sl, target);
  sl->lpVtbl->SetWorkingDirectory(sl, workdir);
  sl->lpVtbl->SetIconLocation(sl, target, 0);
  sl->lpVtbl->SetDescription(sl, L"Blurt - instant auto-typer");
  if (SUCCEEDED(sl->lpVtbl->QueryInterface(sl, &IID_IPersistFile, (void **)&pf))) {
    ok = SUCCEEDED(pf->lpVtbl->Save(pf, path, TRUE));
    pf->lpVtbl->Release(pf);
  }
  sl->lpVtbl->Release(sl);
  return ok;
}

static void ensure_shortcut(const wchar_t *folder, const wchar_t *exe,
    const wchar_t *workdir) {
  if (!folder || !folder[0] || !exe || !exe[0]) return;
  wchar_t path[MAX_PATH];
  if (StringCchPrintfW(path, MAX_PATH, L"%s\\Blurt.lnk", folder) != S_OK) return;
  if (!shortcut_matches(path, exe)) shortcut_write(path, exe, workdir);
}

/* Enforced on every launch: a "Blurt" shortcut on the desktop and in the
   Start Menu, kept pointed at this copy of the executable. */
static void ensure_integrations(void) {
  wchar_t exe[MAX_PATH], workdir[MAX_PATH], folder[MAX_PATH];
  exe_path(exe, MAX_PATH);
  if (!exe[0]) return;
  StringCchCopyW(workdir, MAX_PATH, exe);
  wchar_t *slash = wcsrchr(workdir, L'\\');
  if (slash) *slash = 0;
  if (SHGetFolderPathW(NULL, CSIDL_DESKTOPDIRECTORY, NULL, SHGFP_TYPE_CURRENT, folder) == S_OK)
    ensure_shortcut(folder, exe, workdir);
  if (SHGetFolderPathW(NULL, CSIDL_PROGRAMS, NULL, SHGFP_TYPE_CURRENT, folder) == S_OK)
    ensure_shortcut(folder, exe, workdir);
}

static wchar_t *file_read_utf8(const wchar_t *path) {
  HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
  if (f == INVALID_HANDLE_VALUE) return NULL;
  DWORD size = GetFileSize(f, NULL);
  if (size == INVALID_FILE_SIZE || size == 0) { CloseHandle(f); return NULL; }
  char *buf = malloc(size);
  wchar_t *out = NULL;
  DWORD got = 0;
  if (buf && ReadFile(f, buf, size, &got, NULL)) {
    int off = (got >= 3 && (unsigned char)buf[0] == 0xEF &&
               (unsigned char)buf[1] == 0xBB && (unsigned char)buf[2] == 0xBF) ? 3 : 0;
    int wlen = MultiByteToWideChar(CP_UTF8, 0, buf + off, (int)got - off, NULL, 0);
    if (wlen > 0) {
      out = malloc((wlen + 1) * sizeof(wchar_t));
      if (out) {
        MultiByteToWideChar(CP_UTF8, 0, buf + off, (int)got - off, out, wlen);
        out[wlen] = 0;
      }
    }
  }
  free(buf);
  CloseHandle(f);
  return out;
}

static void file_write_utf8(const wchar_t *path, const wchar_t *text) {
  int len = (int)wcslen(text);
  int bytes = WideCharToMultiByte(CP_UTF8, 0, text, len, NULL, 0, NULL, NULL);
  char *buf = bytes > 0 ? malloc(bytes) : NULL;
  if (bytes > 0 && buf) WideCharToMultiByte(CP_UTF8, 0, text, len, buf, bytes, NULL, NULL);
  HANDLE f = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
  if (f != INVALID_HANDLE_VALUE) {
    DWORD w = 0;
    WriteFile(f, buf, (DWORD)bytes, &w, NULL);
    CloseHandle(f);
  }
  free(buf);
}

static wchar_t *window_text(HWND h) {
  int len = GetWindowTextLengthW(h);
  wchar_t *buf = malloc((len + 1) * sizeof(wchar_t));
  if (!buf) return NULL;
  GetWindowTextW(h, buf, len + 1);
  return buf;
}

/* ---------- typing engine ---------- */
enum { ORDER_SEQUENTIAL, ORDER_RANDOM, ORDER_SHUFFLE };

typedef struct {
  wchar_t *text;
  int len, loops;
  ULONGLONG delay;
  BOOL infinite, jitter, paste, shift_enter;
  int order;
  ClickStep clicks[CLICK_MAX];
  int click_count;
  BOOL clicks_on;
  int click_when;
  HANDLE stop, resume;
} Run;

static BOOL wait_resume_or_stop(Run *r) {
  /* Stop must always win, even while a run is actively typing. Checking the
     resume event first would make F9 look dead because a running run keeps
     resume signaled. */
  if (r->stop && WaitForSingleObject(r->stop, 0) == WAIT_OBJECT_0) return FALSE;
  if (!r->resume || WaitForSingleObject(r->resume, 0) == WAIT_OBJECT_0) return TRUE;
  HANDLE h[2];
  h[0] = r->stop;
  h[1] = r->resume;
  DWORD w = WaitForMultipleObjects(2, h, FALSE, INFINITE);
  return w == WAIT_OBJECT_0 + 1;
}

static BOOL wait_run_delay(Run *r, ULONGLONG ms) {
  while (ms > 0) {
    if (!wait_resume_or_stop(r)) return FALSE;
    DWORD chunk = ms > 100 ? 100 : (DWORD)ms;
    if (WaitForSingleObject(r->stop, chunk) == WAIT_OBJECT_0) return FALSE;
    if (WaitForSingleObject(r->resume, 0) != WAIT_OBJECT_0) continue;
    ms -= chunk;
  }
  return TRUE;
}

static INPUT key_ev(WORD vk, DWORD flags) {
  INPUT in;
  ZeroMemory(&in, sizeof(in));
  in.type = INPUT_KEYBOARD;
  in.ki.wVk = vk;
  in.ki.dwFlags = flags;
  return in;
}

static INPUT uni_ev(WORD unit, DWORD flags) {
  INPUT in;
  ZeroMemory(&in, sizeof(in));
  in.type = INPUT_KEYBOARD;
  in.ki.wScan = unit;
  in.ki.dwFlags = KEYEVENTF_UNICODE | flags;
  return in;
}

static int char_events(wchar_t c, INPUT *out) {
  if (c == L'\n') {
    out[0] = key_ev(VK_RETURN, 0);
    out[1] = key_ev(VK_RETURN, KEYEVENTF_KEYUP);
    return 2;
  }
  if (c == L'\t') {
    out[0] = key_ev(VK_TAB, 0);
    out[1] = key_ev(VK_TAB, KEYEVENTF_KEYUP);
    return 2;
  }
  if (c == L'\r') return 0;
  out[0] = uni_ev((WORD)c, 0);
  out[1] = uni_ev((WORD)c, KEYEVENTF_KEYUP);
  return 2;
}

static void post_progress(int percent, int chars, ULONGLONG *last) {
  ULONGLONG now = GetTickCount64();
  if (now - *last >= 40 || percent >= 100) {
    *last = now;
    PostMessageW(A.hwnd, WM_APP_PROGRESS, (WPARAM)percent, (LPARAM)chars);
  }
}

static void post_runinfo(int passes, int line_no, int src_line, ULONGLONG *last) {
  (void)last;
  if (src_line < 0) src_line = 0;
  if (src_line > 0xFFFF) src_line = 0xFFFF;
  if (line_no < 0) line_no = 0;
  if (line_no > 0xFFFF) line_no = 0xFFFF;
  PostMessageW(A.hwnd, WM_APP_RUNINFO, (WPARAM)passes,
      (LPARAM)(((src_line & 0xFFFF) << 16) | (line_no & 0xFFFF)));
}

static unsigned rnd_next(unsigned *state) {
  unsigned x = *state;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  *state = x;
  return x;
}

static void shuffle_ints(int *a, int n, unsigned *state) {
  for (int i = n - 1; i > 0; i--) {
    int j = (int)(rnd_next(state) % (unsigned)(i + 1));
    int t = a[i]; a[i] = a[j]; a[j] = t;
  }
}

static int newline_events(BOOL shift, INPUT *out) {
  int n = 0;
  if (shift) out[n++] = key_ev(VK_SHIFT, 0);
  out[n++] = key_ev(VK_RETURN, 0);
  out[n++] = key_ev(VK_RETURN, KEYEVENTF_KEYUP);
  if (shift) out[n++] = key_ev(VK_SHIFT, KEYEVENTF_KEYUP);
  return n;
}

static BOOL send_newline_keys(BOOL shift) {
  INPUT in[4];
  int n = newline_events(shift, in);
  return SendInput((UINT)n, in, sizeof(INPUT)) == (UINT)n;
}

/* Put one line on the clipboard, then send Ctrl+V. The caller keeps the
   returned copy so the clipboard can be restored when the run ends.
   Returns 1 on success, 0 if the clipboard is unavailable, -1 if Windows
   refused the paste keystroke. */
static int clip_paste_line(const wchar_t *text, int len, wchar_t **last_set) {
  wchar_t *tmp = malloc(((size_t)len + 1) * sizeof(wchar_t));
  if (!tmp) return 0;
  if (len > 0) memcpy(tmp, text, (size_t)len * sizeof(wchar_t));
  tmp[len] = 0;
  if (!clip_set(tmp)) { free(tmp); return 0; }
  free(*last_set);
  *last_set = tmp;
  INPUT in[4];
  in[0] = key_ev(VK_CONTROL, 0);
  in[1] = key_ev('V', 0);
  in[2] = key_ev('V', KEYEVENTF_KEYUP);
  in[3] = key_ev(VK_CONTROL, KEYEVENTF_KEYUP);
  return SendInput(4, in, sizeof(INPUT)) == 4 ? 1 : -1;
}

static void restore_clipboard(wchar_t *backup, wchar_t *last_set) {
  if (!last_set) return;
  wchar_t *cur = clip_get();
  if (cur && wcscmp(cur, last_set) == 0) clip_set(backup ? backup : L"");
  free(cur);
}

static void post_error(const wchar_t *text) {
  wchar_t *copy = _wcsdup(text);
  if (copy) PostMessageW(A.hwnd, WM_APP_ERROR, 0, (LPARAM)copy);
}

/* Send one line as simulated keystrokes, then its line break.
   Returns 1 while continuing, 0 if stopped, -1 on an input error. */
static int send_line_keys(Run *r, const wchar_t *s, int len) {
  INPUT batch[520];
  int n = 0;
  for (int i = 0; i < len; i++) {
    if ((i & 31) == 0 && !wait_resume_or_stop(r)) return 0;
    if (n > 500) {
      if (SendInput(n, batch, sizeof(INPUT)) != (UINT)n) return -1;
      n = 0;
    }
    n += char_events(s[i], batch + n);
  }
  if (n > 0 && SendInput(n, batch, sizeof(INPUT)) != (UINT)n) return -1;
  return send_newline_keys(r->shift_enter) ? 1 : -1;
}

/* ---------- coordinate clicks ---------- */
static void post_click_status(const wchar_t *text) {
  wchar_t *copy = _wcsdup(text);
  if (copy) PostMessageW(A.hwnd, WM_APP_CLICKSTATUS, 0, (LPARAM)copy);
}

static BOOL send_mouse_click(int x, int y) {
  int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
  int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
  int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
  int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
  if (vw < 2) vw = 2;
  if (vh < 2) vh = 2;
  if (x < vx) x = vx;
  if (x > vx + vw - 1) x = vx + vw - 1;
  if (y < vy) y = vy;
  if (y > vy + vh - 1) y = vy + vh - 1;
  INPUT in[3];
  ZeroMemory(in, sizeof(in));
  in[0].type = INPUT_MOUSE;
  in[0].mi.dx = (LONG)(((long long)(x - vx) * 65535) / (vw - 1));
  in[0].mi.dy = (LONG)(((long long)(y - vy) * 65535) / (vh - 1));
  in[0].mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE |
                     MOUSEEVENTF_VIRTUALDESK;
  in[1].type = INPUT_MOUSE;
  in[1].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
  in[2].type = INPUT_MOUSE;
  in[2].mi.dwFlags = MOUSEEVENTF_LEFTUP;
  return SendInput(3, in, sizeof(INPUT)) == 3;
}

/* Returns 1 to continue, 0 if stopped, -1 when Windows blocked the click. */
static int run_click_steps(Run *r) {
  int total = 0;
  for (int i = 0; i < r->click_count; i++)
    if (r->clicks[i].enabled) total++;
  if (total == 0) return 1;
  int done = 0;
  for (int i = 0; i < r->click_count; i++) {
    ClickStep *s = &r->clicks[i];
    if (!s->enabled) continue;
    if (!wait_resume_or_stop(r)) return 0;
    done++;
    if (!send_mouse_click(s->x, s->y)) return -1;
    wchar_t msg[96];
    StringCchPrintfW(msg, 96, L"Click %d/%d at %d, %d", done, total, s->x, s->y);
    post_click_status(msg);
    if (s->delay_ms > 0 && !wait_run_delay(r, (ULONGLONG)s->delay_ms))
      return 0;
  }
  return 1;
}

/* Run one whole click phase and keep the UI's focus-lock guard in sync.
   Returns 1 to continue, 0 if stopped, -1 on an input error. */
static int run_click_phase(Run *r) {
  if (!r->clicks_on || r->click_count <= 0) return 1;
  PostMessageW(A.hwnd, WM_APP_CLICKS_START, 0, 0);
  int cr = run_click_steps(r);
  PostMessageW(A.hwnd, WM_APP_CLICKS_DONE, 0, 0);
  if (cr < 0) {
    post_error(L"Windows blocked the coordinate click. Run Blurt as administrator if the target is elevated.");
    return -1;
  }
  if (cr == 0) return 0;
  if (!wait_run_delay(r, 40)) return 0;
  return 1;
}

typedef struct { int start, len, src; } MsgLine;

static DWORD WINAPI typing_thread(LPVOID param) {
  Run *r = (Run *)param;
  ULONGLONG last_prog = 0, last_info = 0;
  int passes = 0, typed = 0, total = 0, status = 0, percent = 0;
  MsgLine *lines = NULL;
  int *order = NULL;
  int line_count = 0, total_chars = 0;
  wchar_t *clip_backup = NULL, *clip_last = NULL;
  unsigned rng;

  wchar_t *norm = malloc(((size_t)r->len + 1) * sizeof(wchar_t));
  if (norm) {
    int k = 0;
    for (int i = 0; i < r->len; i++) {
      if (r->text[i] == L'\r' && i + 1 < r->len && r->text[i + 1] == L'\n') continue;
      norm[k++] = (r->text[i] == L'\r') ? L'\n' : r->text[i];
    }
    norm[k] = 0;
    free(r->text);
    r->text = norm;
    r->len = k;
  }

  lines = malloc(((size_t)r->len + 1) * sizeof(MsgLine));
  order = malloc(((size_t)r->len + 1) * sizeof(int));
  if (!lines || !order) {
    post_error(L"Not enough memory for this run.");
    status = 2;
    goto cleanup;
  }

  /* Split only on real newlines: each newline-delimited entry is sent as one
     unit, including its spaces and any visual rows created by word wrap.
     Whitespace-only entries are skipped, matching the dimmed gutter numbers. */
  int ls = 0, src_line = 1;
  for (int i = 0; i <= r->len; i++) {
    if (i == r->len || r->text[i] == L'\n') {
      int le = i;
      while (le > ls && r->text[le - 1] == L'\r') le--;
      BOOL blank = TRUE;
      for (int j = ls; j < le; j++) {
        if (!iswspace(r->text[j])) { blank = FALSE; break; }
      }
      if (!blank) {
        lines[line_count].start = ls;
        lines[line_count].len = le - ls;
        lines[line_count].src = src_line;
        total_chars += le - ls;
        line_count++;
      }
      ls = i + 1;
      src_line++;
    }
  }

  if (!r->infinite) {
    long long t = (long long)total_chars * r->loops;
    total = t > 0x7FFFFFFF ? 0x7FFFFFFF : (int)t;
  }

  rng = (unsigned)GetTickCount64() ^ (unsigned)(size_t)r ^ 0x9E3779B9u;
  if (!rng) rng = 0x9E3779B9u;
  for (int i = 0; i < line_count; i++) order[i] = i;

  if (r->paste) clip_backup = clip_get();

  if (r->click_when == 0) {
    int cr = run_click_phase(r);
    if (cr != 1) { status = cr == 0 ? 1 : 2; goto cleanup; }
  }

  while (!r->infinite ? passes < r->loops : TRUE) {
    if (!wait_resume_or_stop(r)) break;
    passes++;
    if (r->click_when == 1) {
      int cr = run_click_phase(r);
      if (cr != 1) { status = cr == 0 ? 1 : 2; break; }
    }
    if (r->order == ORDER_SHUFFLE && line_count > 1)
      shuffle_ints(order, line_count, &rng);

    for (int slot = 0; slot < line_count; slot++) {
      if (!wait_resume_or_stop(r)) { status = 1; break; }
      int li;
      if (r->order == ORDER_RANDOM)
        li = (int)(rnd_next(&rng) % (unsigned)line_count);
      else if (r->order == ORDER_SHUFFLE)
        li = order[slot];
      else
        li = slot;

      post_runinfo(passes, slot + 1, lines[li].src, &last_info);
      const wchar_t *line = r->text + lines[li].start;
      int line_len = lines[li].len;

      if (r->paste) {
        int pr = clip_paste_line(line, line_len, &clip_last);
        if (pr == 0) {
          post_error(L"Could not use the clipboard for paste mode.");
          status = 2;
          break;
        }
        if (pr < 0) {
          post_error(L"Windows blocked the keystrokes. Run Blurt as administrator if the target is elevated.");
          status = 2;
          break;
        }
        /* Give the target a moment to consume the paste before its Enter. */
        if (!wait_run_delay(r, 35)) { status = 1; break; }
        if (!send_newline_keys(r->shift_enter)) {
          post_error(L"Windows blocked the keystrokes. Run Blurt as administrator if the target is elevated.");
          status = 2;
          break;
        }
      } else {
        int sr = send_line_keys(r, line, line_len);
        if (sr == 0) { status = 1; break; }
        if (sr < 0) {
          post_error(L"Windows blocked the keystrokes. Run Blurt as administrator if the target is elevated.");
          status = 2;
          break;
        }
      }

      typed += line_len;
      percent = total > 0 ? (int)((long long)typed * 100 / total) : 0;
      post_progress(percent, typed, &last_prog);
      InterlockedIncrement64(&A.run_sent);

      BOOL last_of_run = !r->infinite && passes >= r->loops &&
                         slot + 1 >= line_count;
      if (r->click_when == 2 && !last_of_run) {
        int cr = run_click_phase(r);
        if (cr != 1) { status = cr == 0 ? 1 : 2; break; }
      }

      /* The delay belongs between lines, not just between passes: send one
         line, then wait before starting the next. The same wait covers the
         gap from the last line of a pass to the first line of the next. */
      ULONGLONG gap = 0;
      if (!last_of_run) {
        gap = r->delay;
        if (r->jitter && gap > 0) {
          ULONGLONG roll = ((ULONGLONG)rnd_next(&rng) << 32) | rnd_next(&rng);
          gap = roll % (gap + 1);
        }
        /* A zero delay means "as fast as possible", but repeating passes with
           no gap at all can saturate the input queue and freeze the desktop.
           Scale a safety floor with the text length (about 500 chars/sec) so
           long text cannot flood either; the line itself still runs full
           speed. */
        if (gap == 0 && slot + 1 >= line_count) {
          gap = (ULONGLONG)r->len * 2;
          if (gap < 10) gap = 10;
        }
      }
      /* Paste mode needs a moment for the target to read the clipboard before
         the next line replaces it. */
      if (r->paste && gap < 60) gap = 60;
      if (gap > 0 && !wait_run_delay(r, gap)) { status = 1; break; }
    }
    if (status) break;
    if (!r->infinite && passes >= r->loops) break;
  }

cleanup:
  if (r->paste && clip_last) restore_clipboard(clip_backup, clip_last);
  free(clip_backup);
  free(clip_last);
  free(lines);
  free(order);
  if (WaitForSingleObject(r->stop, 0) == WAIT_OBJECT_0 && status == 0) status = 1;
  PostMessageW(A.hwnd, WM_APP_PROGRESS, (WPARAM)percent, (LPARAM)typed);
  PostMessageW(A.hwnd, WM_APP_DONE, (WPARAM)passes, (LPARAM)status);
  free(r->text);
  free(r);
  return 0;
}

/* ---------- ui state ---------- */
static void set_status(const wchar_t *text, int tone) {
  (void)text;
  (void)tone;
}

static void set_state(const wchar_t *text, int tone) {
  StringCchCopyW(A.state, 48, text);
  A.state_tone = tone;
  InvalidateRect(A.hwnd, &A.rc_header, FALSE);
}

static void sync_state_badge(void) {
  if (A.capture) set_state(L"Listening", TONE_BUSY);
  else if (A.running && A.paused) set_state(L"Paused", TONE_WARN);
  else if (A.running) set_state(L"Running", TONE_OK);
  else set_state(L"Idle", TONE_MUTED);
}

/* ---------- session statistics ---------- */
static ULONGLONG session_active_now(void) {
  ULONGLONG ms = A.session_active_ms;
  if (A.active_start) ms += GetTickCount64() - A.active_start;
  return ms;
}

static void session_active_begin(void) {
  A.active_start = GetTickCount64();
}

static void session_active_commit(void) {
  if (!A.active_start) return;
  A.session_active_ms += GetTickCount64() - A.active_start;
  A.active_start = 0;
}

static void session_duration_text(ULONGLONG ms, wchar_t *buf, int cch) {
  unsigned long long s = ms / 1000;
  if (s < 60)
    StringCchPrintfW(buf, cch, L"%llus", s);
  else if (s < 3600)
    StringCchPrintfW(buf, cch, L"%llum %02llus", s / 60, s % 60);
  else
    StringCchPrintfW(buf, cch, L"%lluh %02llum", s / 3600, (s % 3600) / 60);
}

static void session_stats_text(wchar_t *buf, int cch) {
  LONG64 msgs = A.session_msgs + InterlockedCompareExchange64(&A.run_sent, 0, 0);
  if (msgs < 0) msgs = 0;
  wchar_t dur[32];
  wchar_t num[32];
  fmt_int((long long)msgs, num, 32);
  session_duration_text(session_active_now(), dur, 32);
  StringCchPrintfW(buf, cch,
      L"This session\n%s message%s sent \x00B7 %s active\nCounts reset when Blurt restarts.",
      num, msgs == 1 ? L"" : L"s", dur);
}

static void stats_path(wchar_t *out, size_t cch) {
  config_path(out, cch, L"stats.dat");
}

static void lifetime_stats_save(void) {
  wchar_t path[MAX_PATH], tmp[MAX_PATH];
  stats_path(path, MAX_PATH);
  StringCchPrintfW(tmp, MAX_PATH, L"%s.tmp", path);
  wchar_t buf[128];
  /* version|lifetime_sent|lifetime_uptime_sec */
  StringCchPrintfW(buf, 128, L"1|%I64d|%I64u",
      A.lifetime_sent, (unsigned long long)(A.lifetime_uptime_ms / 1000ULL));
  file_write_utf8(tmp, buf);
  MoveFileExW(tmp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
}

static void lifetime_stats_load(void) {
  wchar_t path[MAX_PATH];
  stats_path(path, MAX_PATH);
  wchar_t *data = file_read_utf8(path);
  if (!data) return;
  unsigned long long sent = 0, sec = 0;
  int ver = 0;
  if (swscanf_s(data, L"%d|%llu|%llu", &ver, &sent, &sec) == 3 && ver == 1) {
    A.lifetime_sent = (LONG64)sent;
    A.lifetime_uptime_ms = (ULONGLONG)sec * 1000ULL;
  }
  free(data);
}

static ULONGLONG lifetime_uptime_now(void) {
  return A.lifetime_uptime_ms + session_active_now();
}

static void format_lifetime_stats(wchar_t *out, int cch) {
  LONG64 running = InterlockedCompareExchange64(&A.run_sent, 0, 0);
  if (running < 0) running = 0;
  LONG64 sent = A.lifetime_sent + running;
  if (sent < 0) sent = 0;
  wchar_t num[40];
  fmt_int((long long)sent, num, 40);
  ULONGLONG sec = lifetime_uptime_now() / 1000ULL;
  unsigned long long h = (unsigned long long)(sec / 3600ULL);
  unsigned long long m = (unsigned long long)((sec % 3600ULL) / 60ULL);
  StringCchPrintfW(out, cch, L"Sent: %s \x00B7 Uptime: %lluh %02llum", num, h, m);
}

static void invalidate_lifetime_stats(void) {
  wchar_t text[128];
  format_lifetime_stats(text, 128);
  if (wcscmp(text, A.stats_text) == 0) return;
  StringCchCopyW(A.stats_text, 128, text);
  if (A.hwnd && !IsRectEmpty(&A.rc_stats))
    InvalidateRect(A.hwnd, &A.rc_stats, FALSE);
}

static BOOL is_checked(HWND h) {
  int id = h ? GetDlgCtrlID(h) : 0;
  if (id == ID_INF) return A.inf_opt;
  if (id == ID_JITTER) return A.jitter;
  if (id == ID_SHIFT_ENTER) return A.shift_enter;
  if (id == ID_FOCUS) return A.focus_lock;
  if (id == ID_OPT_TRAY) return A.tray;
  if (id == ID_OPT_AUTOSTOP) return A.autostop_on;
  return FALSE;
}

static void refresh_click_label(void) {
  if (!A.btn_clicks) return;
  wchar_t label[32];
  int active = 0;
  for (int i = 0; i < g_click_count; i++)
    if (g_clicks[i].enabled) active++;
  StringCchPrintfW(label, 32, L"Click steps (%d)", active);
  SetWindowTextW(A.btn_clicks, label);
  /* Owner-draw repaint is a single pass: no erase/background double draw. */
  InvalidateRect(A.btn_clicks, NULL, FALSE);
}

static void refresh_run_options(void) {
  static const wchar_t *order_short[3] = { L"Seq", L"Rnd", L"Shuf" };
  static const wchar_t *order_long[3] = { L"Sequential", L"Random", L"Shuffle" };
  if (A.btn_order) {
    int i = A.order_index;
    if (i < 0) i = 0;
    if (i > 2) i = 2;
    SetWindowTextW(A.btn_order, A.compact ? order_short[i] : order_long[i]);
    InvalidateRect(A.btn_order, NULL, FALSE);
  }
  if (A.btn_typing) {
    SetWindowTextW(A.btn_typing, A.paste_mode ? L"Clipboard" : L"Keystrokes");
    InvalidateRect(A.btn_typing, NULL, FALSE);
  }
  if (A.chk_shift) InvalidateRect(A.chk_shift, NULL, FALSE);
  if (A.chk_focus) InvalidateRect(A.chk_focus, NULL, FALSE);
  if (A.chk_tray) InvalidateRect(A.chk_tray, NULL, FALSE);
  if (A.chk_autostop) InvalidateRect(A.chk_autostop, NULL, FALSE);
  /* Keep numeric edits enabled so all 4 inputs look/feel identical.
     Auto-stop logic only applies values when A.autostop_on is true. */
  if (A.edit_stop_mins) EnableWindow(A.edit_stop_mins, TRUE);
  if (A.edit_stop_msgs) EnableWindow(A.edit_stop_msgs, TRUE);
  if (A.stop_unit) {
    EnableWindow(A.stop_unit, A.autostop_on);
    InvalidateRect(A.stop_unit, NULL, FALSE);
  }
  refresh_click_label();
}

static void set_run_progress_status(const wchar_t *prefix, int tone) {
  wchar_t msg[256], loop[64], line[64];
  if (A.run_pass <= 0) {
    set_status(prefix, tone);
    return;
  }
  if (A.run_infinite) StringCchPrintfW(loop, 64, L"Loop %d/\x221E", A.run_pass);
  else StringCchPrintfW(loop, 64, L"Loop %d/%d", A.run_pass, A.run_loops);
  line[0] = 0;
  if (A.run_line_total > 0 && A.run_line_no > 0)
    StringCchPrintfW(line, 64, L" \x00B7 Line %d/%d", A.run_line_no, A.run_line_total);
  StringCchPrintfW(msg, 256, L"%s \x00B7 %s%s", prefix, loop, line);
  set_status(msg, tone);
}

static void set_infinite(BOOL on, BOOL update_text) {
  if (A.inf_opt != on) {
    A.inf_opt = on;
    InvalidateRect(A.chk_inf, NULL, FALSE);
  }
  if (update_text) {
    wchar_t cur[16], buf[16];
    GetWindowTextW(A.edit_loops, cur, 16);
    StringCchCopyW(buf, 16, on ? L"\x221E" : L"1");
    if (wcscmp(cur, buf) != 0) {
      A.syncing_loops = TRUE;
      SetWindowTextW(A.edit_loops, buf);
      A.syncing_loops = FALSE;
    }
  }
  EnableWindow(A.edit_loops, !A.inf_opt);
}

static void sync_loops_status(void) {
  wchar_t msg[96];
  if (A.inf_opt) {
    set_status(L"Infinite is on.", TONE_MUTED);
    return;
  }
  int v = read_int(A.edit_loops, 1, 1, 999999);
  if (v < 1) v = 1;
  StringCchPrintfW(msg, 96, L"Infinite is off. Loops set to %d.", v);
  set_status(msg, TONE_MUTED);
}

static void set_editor_margins(void) {
  RECT cr;
  RECT fmt;
  int pxl = S(8), pxr = S(12), py = S(14);
  if (!A.text) return;
  GetClientRect(A.text, &cr);
  fmt.left = pxl;
  fmt.top = py;
  fmt.right = cr.right - pxr;
  fmt.bottom = cr.bottom - py;
  if (fmt.right < fmt.left) fmt.right = fmt.left;
  if (fmt.bottom < fmt.top) fmt.bottom = fmt.top;
  SendMessageW(A.text, EM_SETRECT, 0, (LPARAM)&fmt);
}

static void sync_editor_scrollbar(BOOL force) {
  HDC dc;
  HGDIOBJ old;
  TEXTMETRICW tm;
  int lines, avail;
  BOOL show;

  if (!A.text || A.rc_text.bottom <= A.rc_text.top) return;
  dc = GetDC(A.text);
  old = SelectObject(dc, A.f_mono);
  GetTextMetricsW(dc, &tm);
  SelectObject(dc, old);
  ReleaseDC(A.text, dc);

  lines = (int)SendMessageW(A.text, EM_GETLINECOUNT, 0, 0);
  avail = (A.rc_text.bottom - A.rc_text.top) - S(16);
  show = lines * (int)tm.tmHeight > avail;
  if (show != editor_scroll_shown) {
    editor_scroll_shown = show;
    ShowScrollBar(A.text, SB_VERT, show);
    ShowScrollBar(A.text, SB_HORZ, FALSE);
    InvalidateRect(A.text, NULL, TRUE);
    force = TRUE;
  }
  if (force) set_editor_margins();
}

static int gutter_digit_bucket(int entries) {
  int digits = 1;
  int t = entries > 1 ? entries : 1;
  while (t >= 10 && digits < 10) { digits++; t /= 10; }
  if (digits < 2) digits = 2;
  if (digits > 6) digits = 6; /* cap: comfortable for 5 digits, no hijack on extremes */
  return digits;
}

static int gutter_width_for(HDC dc, int entries) {
  int digits = gutter_digit_bucket(entries);
  wchar_t sample[16];
  for (int i = 0; i < digits && i < 15; i++) sample[i] = L'8';
  sample[digits] = 0;
  int w = text_w(dc, A.f_mono ? A.f_mono : A.f_body, sample) + S(20);
  int min_w = A.compact ? S(38) : S(46);
  int max_w = A.compact ? S(72) : S(92);
  if (w < min_w) w = min_w;
  if (w > max_w) w = max_w;
  return w;
}

/* Gutter width is set by layout() only. EN_CHANGE must never reposition the
   EDIT control: MoveWindow/SetWindowPos there re-wraps the text and makes the
   message-pool body visibly shake while typing, deleting or pasting. */

/* Compute counters and gutter state only. Painting is the caller's choice so
   EN_CHANGE can avoid broad parent/child invalidations. */
static int gutter_sig_entry(void) {
  /* Used to gate gutter redraws: 0 = empty, else 1-based logical entry. */
  return active_logical_entry();
}

static BOOL gutter_should_repaint(int old_entries, int old_active, int old_bucket) {
  if (gutter_digit_bucket(A.gutter_entries) != old_bucket) return TRUE;
  if (A.gutter_entries != old_entries) return TRUE;
  if (A.gutter_active != old_active) return TRUE;
  return FALSE;
}

static void nav_invalidate_gutter_if_needed(int old_entries, int old_active, int old_bucket) {
  if (A.gutter && gutter_should_repaint(old_entries, old_active, old_bucket))
    InvalidateRect(A.gutter, NULL, FALSE);
}

static void nav_refresh_gutter(void) {
  int old_entries = A.gutter_entries;
  int old_active = A.gutter_active;
  int old_bucket = gutter_digit_bucket(A.gutter_entries);
  compute_counts();
  nav_invalidate_gutter_if_needed(old_entries, old_active, old_bucket);
}

static void nav_set_caret(int pos) {
  if (!A.text) return;
  int len = GetWindowTextLengthW(A.text);
  if (pos < 0) pos = 0;
  if (pos > len) pos = len;
  SendMessageW(A.text, EM_SETSEL, (WPARAM)pos, (LPARAM)pos);
  SendMessageW(A.text, EM_SCROLLCARET, 0, 0);
  nav_refresh_gutter();
}

static void nav_step(int dir) {
  if (!A.text || !IsWindow(A.text)) return;
  int len = GetWindowTextLengthW(A.text);
  DWORD sel_start = 0, sel_end = 0;
  SendMessageW(A.text, EM_GETSEL, (WPARAM)&sel_start, (LPARAM)&sel_end);
  int caret = (int)sel_end;
  int start = (int)sel_start;
  if (start < 0) start = 0;
  if (caret < 0) caret = 0;
  if (start > len) start = len;
  if (caret > len) caret = len;

  if (dir == 0 || dir == 3) { /* left / right */
    int next = caret + (dir == 3 ? 1 : -1);
    nav_set_caret(next);
    return;
  }

  /* Up/down by visual line, preserve column. */
  int line = (int)SendMessageW(A.text, EM_LINEFROMCHAR, (WPARAM)caret, 0);
  int line_start = (int)SendMessageW(A.text, EM_LINEINDEX, line, 0);
  if (line_start < 0) line_start = 0;
  int col = caret - line_start;
  if (col < 0) col = 0;
  int target_line = line + (dir == 2 ? 1 : -1);
  int line_count = (int)SendMessageW(A.text, EM_GETLINECOUNT, 0, 0);
  if (target_line < 0) { nav_set_caret(0); return; }
  if (target_line >= line_count) { nav_set_caret(len); return; }
  int target_start = (int)SendMessageW(A.text, EM_LINEINDEX, target_line, 0);
  if (target_start < 0) target_start = 0;
  int target_len = (int)SendMessageW(A.text, EM_LINELENGTH, (WPARAM)target_start, 0);
  if (target_len < 0) target_len = 0;
  int next = target_start + (col < target_len ? col : target_len);
  nav_set_caret(next);
}

static HWND nav_button_hwnd(int dir) {
  switch (dir) {
    case 0: return A.btn_nav_left;
    case 1: return A.btn_nav_up;
    case 2: return A.btn_nav_down;
    case 3: return A.btn_nav_right;
    default: return NULL;
  }
}

static void nav_stop(void) {
  int old = A.nav_dir;
  if (A.nav_dir < 0 && !A.nav_capture) return;
  A.nav_dir = -1;
  A.nav_capture = FALSE;
  A.nav_stage = 0;
  A.nav_next_tick = 0;
  KillTimer(A.hwnd, 6);
  if (GetCapture() == A.hwnd) ReleaseCapture();
  {
    HWND h = nav_button_hwnd(old);
    if (h) InvalidateRect(h, NULL, TRUE);
  }
}

static void nav_tick(void) {
  if (A.nav_dir < 0) { nav_stop(); return; }
  nav_step(A.nav_dir);
  /* Hold-to-accelerate: immediate first step already happened on mouse-down;
     repeat starts with no intentional delay, then ramps. */
  int delay = 18;
  if (A.nav_stage <= 1) delay = 90;
  else if (A.nav_stage == 2) delay = 45;
  else delay = 18;
  if (A.nav_stage < 4) A.nav_stage++;
  A.nav_next_tick = GetTickCount() + (DWORD)delay;
  SetTimer(A.hwnd, 6, (UINT)delay, NULL);
}

static void nav_start(int dir) {
  nav_stop();
  A.nav_dir = dir;
  A.nav_stage = 0;
  A.nav_next_tick = 0;
  A.nav_capture = TRUE;
  SetCapture(A.hwnd);
  if (A.text && GetFocus() != A.text) SetFocus(A.text);
  nav_step(dir); /* immediate step, zero delay */
  A.nav_stage = 1;
  A.nav_next_tick = GetTickCount();
  SetTimer(A.hwnd, 6, 1, NULL); /* start repeating immediately */
  {
    HWND h = nav_button_hwnd(dir);
    if (h) InvalidateRect(h, NULL, TRUE);
  }
}

static void compute_counts(void) {
  int len = A.text ? GetWindowTextLengthW(A.text) : 0;
  A.chars = len;
  A.words = 0;
  A.lines = 0;
  A.gutter_entries = 1;
  /* Empty buffer still has one logical row. 0 is the empty-state sentinel so
     EN_CHANGE/gutter cache see the change from a real active entry to empty. */
  A.gutter_active = 0;
  if (len > 0) {
    wchar_t *buf = malloc(((size_t)len + 1) * sizeof(wchar_t));
    if (buf) {
      int lines = 0, words = 0, entries = 1;
      BOOL line_has_text = FALSE, in_word = FALSE;
      GetWindowTextW(A.text, buf, len + 1);
      DWORD sel = (DWORD)SendMessageW(A.text, EM_GETSEL, 0, 0);
      int caret = (int)LOWORD(sel);
      if (caret < 0) caret = 0;
      if (caret > len) caret = len;
      for (int i = 0; i < len; i++) {
        if (i == caret) A.gutter_active = entries;
        wchar_t ch = buf[i];
        if (ch == L'\r' || ch == L'\n') {
          if (ch == L'\n') entries++;
          if (line_has_text) lines++;
          line_has_text = FALSE;
          in_word = FALSE;
          if (ch == L'\r' && i + 1 < len && buf[i + 1] == L'\n') i++;
        } else if (iswspace(ch)) {
          in_word = FALSE;
        } else {
          line_has_text = TRUE;
          if (!in_word) {
            words++;
            in_word = TRUE;
          }
        }
      }
      if (line_has_text) lines++;
      if (caret >= len) A.gutter_active = entries;
      A.lines = lines;
      A.words = words;
      A.gutter_entries = entries;
      free(buf);
    }
  }
}

/* The exact readout string shown on the pool bar; shared by the painter and
   EN_CHANGE so the double-buffered cache can detect a real content change. */
static void format_pool_stats(wchar_t *out, int cch) {
  const wchar_t *line_word = (A.lines == 1) ? L"Line" : L"Lines";
  StringCchPrintfW(out, cch,
      L"%d Characters \x00B7 %d Words \x00B7 %d %s",
      A.chars, A.words, A.lines, line_word);
}

static void update_count(void) {
  compute_counts();
  sync_editor_scrollbar(FALSE);
  InvalidateRect(A.gutter, NULL, TRUE);
  InvalidateRect(A.btn_pool, NULL, FALSE);
  pool_touch();
}

/* ---------- resources ---------- */
static void init_brushes(void) {
  A.b_bg = CreateSolidBrush(CLR_BG);
  A.b_panel = CreateSolidBrush(CLR_PANEL);
  A.b_panel2 = CreateSolidBrush(CLR_PANEL2);
  A.b_edit = CreateSolidBrush(CLR_EDIT);
  A.b_accent = CreateSolidBrush(CLR_ACCENT);
  A.b_accent_soft = CreateSolidBrush(CLR_ACCENT_SOFT);
  A.b_accent_press = CreateSolidBrush(CLR_ACCENT_PRESS);
  A.b_danger_bg = CreateSolidBrush(CLR_DANGER_BG);
  A.b_chip = CreateSolidBrush(RGB(29, 41, 66));
  A.b_ok_soft = CreateSolidBrush(CLR_OK_SOFT);
  A.b_warn_soft = CreateSolidBrush(CLR_WARN_SOFT);
  A.b_busy_soft = CreateSolidBrush(CLR_BUSY_SOFT);
}

static void init_fonts(void) {
  A.f_title = make_font(12, BLURT_WEIGHT_REG); /* headers */
  A.f_chip = make_font(9, BLURT_WEIGHT_REG);   /* primary status pill */
  A.f_body = make_font(10, BLURT_WEIGHT_REG);  /* controls & editor */
  A.f_sub = make_font(9, BLURT_WEIGHT_REG);    /* secondary labels */
  /* Aliases: one face/weight on every control, numeric input, and editor. */
  A.f_button = A.f_body;
  A.f_mono = A.f_body;
  A.f_num = A.f_body;
}

static void center_numeric_edit(HWND edit);
static void apply_fonts(void) {
  SendMessageW(A.text, WM_SETFONT, (WPARAM)A.f_mono, TRUE);
  SendMessageW(A.gutter, WM_SETFONT, (WPARAM)A.f_mono, TRUE);
  SendMessageW(A.edit_loops, WM_SETFONT, (WPARAM)A.f_num, TRUE);
  SendMessageW(A.edit_seconds, WM_SETFONT, (WPARAM)A.f_num, TRUE);
  SendMessageW(A.unit, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.stop_unit, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.chk_inf, WM_SETFONT, (WPARAM)A.f_sub, TRUE);
  SendMessageW(A.btn_order, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.btn_typing, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.chk_shift, WM_SETFONT, (WPARAM)A.f_sub, TRUE);
  SendMessageW(A.chk_focus, WM_SETFONT, (WPARAM)A.f_sub, TRUE);
  SendMessageW(A.btn_clicks, WM_SETFONT, (WPARAM)A.f_sub, TRUE);
  SendMessageW(A.chk_tray, WM_SETFONT, (WPARAM)A.f_sub, TRUE);
  SendMessageW(A.chk_startup, WM_SETFONT, (WPARAM)A.f_sub, TRUE);
  SendMessageW(A.chk_autostop, WM_SETFONT, (WPARAM)A.f_sub, TRUE);
  SendMessageW(A.edit_stop_mins, WM_SETFONT, (WPARAM)A.f_num, TRUE);
  SendMessageW(A.edit_stop_msgs, WM_SETFONT, (WPARAM)A.f_num, TRUE);
  HWND numerics[4] = { A.edit_loops, A.edit_seconds, A.edit_stop_mins,
                       A.edit_stop_msgs };
  for (int i = 0; i < 4; i++) {
    SendMessageW(numerics[i], EM_SETMARGINS,
        EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(S(10), S(10)));
    SendMessageW(numerics[i], EM_SETLIMITTEXT, 15, 0);
    center_numeric_edit(numerics[i]);
  }
  if (A.find_edit) SendMessageW(A.find_edit, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.find_prev, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.find_next, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.find_close, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  HWND smalls[5] = { A.btn_paste, A.btn_copy, A.btn_clear, A.btn_export, A.btn_import };
  for (int i = 0; i < 5; i++) SendMessageW(smalls[i], WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.btn_hot_start, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.btn_hot_stop, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.btn_hot_pause, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.btn_hot_resume, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.btn_pool, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.btn_nav_left, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.btn_nav_up, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.btn_nav_down, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.btn_nav_right, WM_SETFONT, (WPARAM)A.f_button, TRUE);
}

static void rebuild_fonts(void) {
  HFONT t = A.f_title, s = A.f_sub, b = A.f_body, c = A.f_chip;
  init_fonts();
  if (g_d2d_rt) d2_rebuild_fonts();
  apply_fonts();
  DeleteObject(t); DeleteObject(s); DeleteObject(b); DeleteObject(c);
}

static HBRUSH brush_bg(void) { return A.b_bg; }

static void work_area(RECT *wa) {
  SystemParametersInfoW(SPI_GETWORKAREA, 0, wa, 0);
  if (wa->right <= wa->left || wa->bottom <= wa->top) {
    wa->left = 0; wa->top = 0;
    wa->right = GetSystemMetrics(SM_CXSCREEN);
    wa->bottom = GetSystemMetrics(SM_CYSCREEN);
  }
}

static int clamp_i(int v, int lo, int hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

static void clamp_window_to_work_area(HWND hwnd) {
  RECT wa, r;
  work_area(&wa);
  GetWindowRect(hwnd, &r);
  /* Keep the same minimums as WM_GETMINMAXINFO so the layout never has to
     arrange controls in a window too small to hold them. */
  int max_w = wa.right - wa.left, max_h = wa.bottom - wa.top;
  int min_w = S(720), min_h = S(520);
  if (min_w > max_w) min_w = max_w;
  if (min_h > max_h) min_h = max_h;
  int w = clamp_i(r.right - r.left, min_w, max_w);
  int h = clamp_i(r.bottom - r.top, min_h, max_h);
  int x = clamp_i(r.left, wa.left, wa.right - w);
  int y = clamp_i(r.top, wa.top, wa.bottom - h);
  SetWindowPos(hwnd, NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
}

static void center_window(HWND hwnd) {
  RECT wa;
  work_area(&wa);
  int max_w = wa.right - wa.left, max_h = wa.bottom - wa.top;
  int min_w = S(720), min_h = S(520);
  if (min_w > max_w) min_w = max_w;
  if (min_h > max_h) min_h = max_h;
  int w = clamp_i(S(780), min_w, max_w);
  int h = clamp_i(S(700), min_h, max_h);
  int x = wa.left + (wa.right - wa.left - w) / 2;
  int y = wa.top + (wa.bottom - wa.top - h) / 2;
  SetWindowPos(hwnd, NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
}

/* ---------- controls ---------- */
static void create_controls(HWND hwnd) {
  HINSTANCE inst = GetModuleHandleW(NULL);
  DWORD style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW;

  A.text = CreateWindowExW(0, L"EDIT", NULL,
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_MULTILINE |
      ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL,
      0, 0, 10, 10, hwnd, (HMENU)ID_TEXT, inst, NULL);
  SendMessageW(A.text, EM_SETLIMITTEXT, 0x7FFFFFFE, 0);
  SetWindowTheme(A.text, L"DarkMode_Explorer", NULL);

  A.gutter = CreateWindowExW(0, L"STATIC", NULL,
      WS_CHILD | WS_VISIBLE | SS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_GUTTER, inst, NULL);
  /* The parent draws the only visible editor frame in its buffered WM_PAINT.
     Children are inset inside A.rc_editor and the parent uses
     WS_CLIPCHILDREN, so no child client or non-client paint can reach it.
     Keep these bits cleared so no WS_BORDER / WS_EX_CLIENTEDGE edge appears. */
  SetWindowLongW(A.text, GWL_STYLE,
      GetWindowLongW(A.text, GWL_STYLE) & ~WS_BORDER);
  SetWindowLongW(A.text, GWL_EXSTYLE,
      GetWindowLongW(A.text, GWL_EXSTYLE) & ~WS_EX_CLIENTEDGE);
  SetWindowLongW(A.gutter, GWL_STYLE,
      GetWindowLongW(A.gutter, GWL_STYLE) & ~WS_BORDER);
  SetWindowLongW(A.gutter, GWL_EXSTYLE,
      GetWindowLongW(A.gutter, GWL_EXSTYLE) & ~WS_EX_CLIENTEDGE);

  A.edit_loops = CreateWindowExW(0, L"EDIT", L"1",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER | ES_AUTOHSCROLL,
      0, 0, 10, 10, hwnd, (HMENU)ID_LOOPS, inst, NULL);
  A.edit_seconds = CreateWindowExW(0, L"EDIT", L"0",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
      0, 0, 10, 10, hwnd, (HMENU)ID_SECONDS, inst, NULL);

  A.unit = CreateWindowExW(0, L"BUTTON", UNIT_NAMES[0], style,
      0, 0, 10, 10, hwnd, (HMENU)ID_UNIT, inst, NULL);

  A.chk_inf = CreateWindowExW(0, L"BUTTON", L"Infinite", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_INF, inst, NULL);

  A.btn_order = CreateWindowExW(0, L"BUTTON", L"Sequential", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_ORDER, inst, NULL);
  A.btn_typing = CreateWindowExW(0, L"BUTTON", L"Keystrokes", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_TYPING, inst, NULL);
  A.chk_shift = CreateWindowExW(0, L"BUTTON", L"Shift+Enter", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_SHIFT_ENTER, inst, NULL);
  A.chk_focus = CreateWindowExW(0, L"BUTTON", L"Focus Lock", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_FOCUS, inst, NULL);
  A.btn_clicks = CreateWindowExW(0, L"BUTTON", L"Click steps", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_CLICKS, inst, NULL);
  SetWindowSubclass(A.btn_clicks, hover_btn_proc, ID_CLICKS, 0);

  A.chk_tray = CreateWindowExW(0, L"BUTTON", L"Tray", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_OPT_TRAY, inst, NULL);
  A.chk_startup = CreateWindowExW(0, L"BUTTON", L"Start with Windows", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_OPT_STARTUP, inst, NULL);
  SetWindowSubclass(A.chk_startup, hover_btn_proc, ID_OPT_STARTUP, 0);
  A.chk_autostop = CreateWindowExW(0, L"BUTTON", L"Auto-stop", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_OPT_AUTOSTOP, inst, NULL);
  A.edit_stop_mins = CreateWindowExW(0, L"EDIT", L"0",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER | ES_AUTOHSCROLL,
      0, 0, 10, 10, hwnd, (HMENU)ID_OPT_MINUTES, inst, NULL);
  A.stop_unit = CreateWindowExW(0, L"BUTTON", UNIT_NAMES[1], style,
      0, 0, 10, 10, hwnd, (HMENU)ID_STOP_UNIT, inst, NULL);
  A.edit_stop_msgs = CreateWindowExW(0, L"EDIT", L"0",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER | ES_AUTOHSCROLL,
      0, 0, 10, 10, hwnd, (HMENU)ID_OPT_MESSAGES, inst, NULL);
  SetWindowTheme(A.edit_loops, L"DarkMode_Explorer", NULL);
  SetWindowTheme(A.edit_seconds, L"DarkMode_Explorer", NULL);
  SetWindowTheme(A.edit_stop_mins, L"DarkMode_Explorer", NULL);
  SetWindowTheme(A.edit_stop_msgs, L"DarkMode_Explorer", NULL);

  A.btn_export = CreateWindowExW(0, L"BUTTON", L"Export", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_EXPORT, inst, NULL);
  A.btn_import = CreateWindowExW(0, L"BUTTON", L"Import", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_IMPORT, inst, NULL);
  A.btn_paste = CreateWindowExW(0, L"BUTTON", L"Paste", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_PASTE, inst, NULL);
  A.btn_copy = CreateWindowExW(0, L"BUTTON", L"Copy", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_COPY, inst, NULL);
  A.btn_clear = CreateWindowExW(0, L"BUTTON", L"Clear", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_CLEAR, inst, NULL);
  SetWindowSubclass(A.btn_import, hover_btn_proc, ID_IMPORT, 0);
  SetWindowSubclass(A.btn_export, hover_btn_proc, ID_EXPORT, 0);
  SetWindowSubclass(A.btn_paste, hover_btn_proc, ID_PASTE, 0);
  SetWindowSubclass(A.btn_copy, hover_btn_proc, ID_COPY, 0);
  SetWindowSubclass(A.btn_clear, hover_btn_proc, ID_CLEAR, 0);

  A.btn_pool = CreateWindowExW(0, L"BUTTON", L"Message Pool", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_POOL, inst, NULL);
  A.btn_nav_left = CreateWindowExW(0, L"BUTTON", L"\x2190", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_NAV_LEFT, inst, NULL);
  A.btn_nav_up = CreateWindowExW(0, L"BUTTON", L"\x2191", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_NAV_UP, inst, NULL);
  A.btn_nav_down = CreateWindowExW(0, L"BUTTON", L"\x2193", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_NAV_DOWN, inst, NULL);
  A.btn_nav_right = CreateWindowExW(0, L"BUTTON", L"\x2192", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_NAV_RIGHT, inst, NULL);
  SetWindowSubclass(A.btn_order, hover_btn_proc, ID_ORDER, 0);
  SetWindowSubclass(A.btn_typing, hover_btn_proc, ID_TYPING, 0);
  SetWindowSubclass(A.unit, hover_btn_proc, ID_UNIT, 0);
  SetWindowSubclass(A.stop_unit, hover_btn_proc, ID_STOP_UNIT, 0);
  SetWindowSubclass(A.btn_pool, hover_btn_proc, ID_POOL, 0);
  SetWindowSubclass(A.btn_nav_left, hover_btn_proc, ID_NAV_LEFT, 0);
  SetWindowSubclass(A.btn_nav_up, hover_btn_proc, ID_NAV_UP, 0);
  SetWindowSubclass(A.btn_nav_down, hover_btn_proc, ID_NAV_DOWN, 0);
  SetWindowSubclass(A.btn_nav_right, hover_btn_proc, ID_NAV_RIGHT, 0);

  A.btn_hot_start = CreateWindowExW(0, L"BUTTON", L"F8", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_HOT_START, inst, NULL);
  A.btn_hot_stop = CreateWindowExW(0, L"BUTTON", L"F9", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_HOT_STOP, inst, NULL);
  A.btn_hot_pause = CreateWindowExW(0, L"BUTTON", L"F10", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_HOT_PAUSE, inst, NULL);
  A.btn_hot_resume = CreateWindowExW(0, L"BUTTON", L"F11", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_HOT_RESUME, inst, NULL);

  A.progress = CreateWindowExW(0, L"STATIC", NULL,
      WS_CHILD | WS_VISIBLE | SS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_PROGRESS, inst, NULL);

  A.find_edit = CreateWindowExW(0, L"EDIT", L"",
      WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
      0, 0, 10, 10, hwnd, (HMENU)ID_FIND, inst, NULL);
  SendMessageW(A.find_edit, EM_SETLIMITTEXT, 255, 0);
  SetWindowTheme(A.find_edit, L"DarkMode_Explorer", NULL);
  A.find_prev = CreateWindowExW(0, L"BUTTON", L"Prev", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_FIND_PREV, inst, NULL);
  A.find_next = CreateWindowExW(0, L"BUTTON", L"Next", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_FIND_NEXT, inst, NULL);
  A.find_close = CreateWindowExW(0, L"BUTTON", L"Close", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_FIND_CLOSE, inst, NULL);
  SetWindowSubclass(A.text, editor_proc, 2, 0);
  SetWindowSubclass(A.find_edit, find_edit_proc, 1, 0);

  apply_fonts();
}

static void refresh_hotkey_labels(void) {
  if (!A.btn_hot_start || !A.btn_hot_stop) return;
  const wchar_t *waiting = A.compact ? L"Press key" : L"Press a key...";
  SetWindowTextW(A.btn_hot_start,
      A.capture == ID_HOT_START ? waiting : A.hot_start_label);
  SetWindowTextW(A.btn_hot_stop,
      A.capture == ID_HOT_STOP ? waiting : A.hot_stop_label);
  SetWindowTextW(A.btn_hot_pause,
      A.capture == ID_HOT_PAUSE ? waiting : A.hot_pause_label);
  SetWindowTextW(A.btn_hot_resume,
      A.capture == ID_HOT_RESUME ? waiting : A.hot_resume_label);
}

/* ---------- layout ---------- */
static void set_rect(RECT *r, int l, int t, int right, int bottom) {
  r->left = l; r->top = t; r->right = right; r->bottom = bottom;
}

static void center_numeric_edit(HWND edit) {
  if (!edit || !IsWindow(edit)) return;
  RECT cr; GetClientRect(edit, &cr);
  if ((cr.right - cr.left) < 10 || (cr.bottom - cr.top) < 10) return;
  HDC dc = GetDC(edit);
  if (!dc) return;
  HFONT f = (HFONT)SendMessageW(edit, WM_GETFONT, 0, 0);
  HGDIOBJ of = f ? SelectObject(dc, f) : NULL;
  TEXTMETRICW tm; ZeroMemory(&tm, sizeof(tm)); GetTextMetricsW(dc, &tm);
  if (of) SelectObject(dc, of);
  ReleaseDC(edit, dc);
  int th = tm.tmHeight > 0 ? (int)tm.tmHeight : (cr.bottom - cr.top - 2);
  int ch = cr.bottom - cr.top;
  int top = (ch - th) / 2;
  if (top < 2) top = 2; /* clean visual centering for single-line numbers */
  int bottom = top + th;
  if (bottom > ch - 2) bottom = ch - 2;
  if (bottom <= top + 8) bottom = ch - 2;
  RECT ir;
  ir.left = S(12);
  ir.right = (cr.right - cr.left) - S(12);
  if (ir.right < ir.left + S(8)) ir.right = cr.right - cr.left - 2;
  ir.top = top;
  ir.bottom = bottom;
  SendMessageW(edit, EM_SETRECTNP, 0, (LPARAM)&ir);
}

static void layout(void) {
  RECT rc;
  GetClientRect(A.hwnd, &rc);
  int W = rc.right, H = rc.bottom;
  /* Use the window's live DPI for every scaled value so the layout follows
     the monitor the window is actually on. WM_GETMINMAXINFO already enforces
     the minimum size; resizing from here would recurse through WM_SIZE. */
  {
    UINT d = GetDpiForWindow(A.hwnd);
    if (d) A.dpi = (int)d;
  }
  /* At the very minimum height the dense (compact) arrangement is the only one
     that fits an editor plus the RUN card without overlap. */
  A.compact = H <= S(520);
  int m = A.compact ? S(12) : S(16);
  int gap = A.compact ? S(10) : S(14);
  int outer = A.compact ? S(6) : S(8);
  int header_h = A.compact ? S(36) : S(48);
  int toolbar_h = A.compact ? S(32) : S(40);
  int prog_h = S(4);

  set_rect(&A.rc_header, m, outer, W - m, outer + header_h);

  /* Message-pool nav cluster (right side of header, left of status pill). */
  {
    int nav_h = toolbar_h - S(14); /* match toolbar button height */
    int nav_w = A.compact ? S(28) : S(32);
    int nav_gap = S(4);
    int nav_y = A.rc_header.top + (header_h - nav_h) / 2;
    int nav_right_edge = A.rc_header.right - S(2);
    int nav_left_edge = nav_right_edge - (nav_w * 4 + nav_gap * 3);
    set_rect(&A.rc_nav_left, nav_left_edge, nav_y, nav_left_edge + nav_w, nav_y + nav_h);
    set_rect(&A.rc_nav_up, A.rc_nav_left.right + nav_gap, nav_y, A.rc_nav_left.right + nav_gap + nav_w, nav_y + nav_h);
    set_rect(&A.rc_nav_down, A.rc_nav_up.right + nav_gap, nav_y, A.rc_nav_up.right + nav_gap + nav_w, nav_y + nav_h);
    set_rect(&A.rc_nav_right, A.rc_nav_down.right + nav_gap, nav_y, A.rc_nav_down.right + nav_gap + nav_w, nav_y + nav_h);
    MoveWindow(A.btn_nav_left, A.rc_nav_left.left, A.rc_nav_left.top, nav_w, nav_h, TRUE);
    MoveWindow(A.btn_nav_up, A.rc_nav_up.left, A.rc_nav_up.top, nav_w, nav_h, TRUE);
    MoveWindow(A.btn_nav_down, A.rc_nav_down.left, A.rc_nav_down.top, nav_w, nav_h, TRUE);
    MoveWindow(A.btn_nav_right, A.rc_nav_right.left, A.rc_nav_right.top, nav_w, nav_h, TRUE);
  }

  /* No gap: header row sits flush with the Message Pool card below. */
  int header_gap = 0;
  int toolbar_y = A.rc_header.bottom + header_gap;
  set_rect(&A.rc_toolbar, m, toolbar_y, W - m, toolbar_y + toolbar_h);

  HDC dc = GetDC(A.hwnd);
  HWND small_btns[5] = { A.btn_import, A.btn_export, A.btn_paste, A.btn_copy, A.btn_clear };
  const wchar_t *small_labels[5] = { L"Import", L"Export", L"Paste", L"Copy", L"Clear" };
  int small_w[5], total_w = 0;
  for (int i = 0; i < 5; i++) {
    small_w[i] = text_w(dc, A.f_body, small_labels[i]) + (A.compact ? S(16) : S(24));
    if (small_w[i] < (A.compact ? S(48) : S(58))) small_w[i] = A.compact ? S(48) : S(58);
    total_w += small_w[i];
  }
  ReleaseDC(A.hwnd, dc);
  int btn_gap = S(8);
  total_w += 4 * btn_gap;

  int inner_pad = S(10);
  int inner_top = A.rc_toolbar.top + S(7);
  int inner_h = A.rc_toolbar.bottom - A.rc_toolbar.top - S(14);
  int small_start = A.rc_toolbar.right - inner_pad - total_w;
  if (small_start < A.rc_toolbar.left + inner_pad) small_start = A.rc_toolbar.left + inner_pad;
  int bx = small_start;
  for (int i = 0; i < 5; i++) {
    MoveWindow(small_btns[i], bx, inner_top, small_w[i], inner_h, TRUE);
    bx += small_w[i] + btn_gap;
  }
  set_rect(&A.rc_pool, A.rc_toolbar.left + inner_pad, inner_top,
      small_start - S(10), inner_top + inner_h);
  if (A.rc_pool.right < A.rc_pool.left) A.rc_pool.right = A.rc_pool.left;
  MoveWindow(A.btn_pool, A.rc_pool.left, A.rc_pool.top,
      A.rc_pool.right - A.rc_pool.left, A.rc_pool.bottom - A.rc_pool.top, TRUE);

  HDC mdc = GetDC(A.hwnd);
  if (A.gutter_entries < 1) A.gutter_entries = 1;
  A.gutter_w = gutter_width_for(mdc, A.gutter_entries);
  int gutter_w = A.gutter_w;
  int text_y = A.rc_toolbar.bottom + outer;
  int prog_y = H - m; /* progress strip is flush/hidden */
  int bottom_gap = A.compact ? S(4) : S(6);

  int find_h = A.compact ? S(26) : S(30);
  if (A.find_open) {
    set_rect(&A.rc_find, m, text_y, W - m, text_y + find_h);
    text_y = A.rc_find.bottom + outer;
  } else {
    SetRectEmpty(&A.rc_find);
  }

  int pad = A.compact ? S(8) : S(12);
  int label_h = A.compact ? S(10) : S(12);
  int field_h = A.compact ? S(20) : S(24);
  int group_label = A.compact ? S(10) : S(16);
  int field_w = A.compact ? S(38) : S(44);
  int unit_w = A.compact ? S(76) : S(86);
  int second_offset = A.compact ? S(74) : S(96);
  int unit_gap = A.compact ? S(14) : S(18);
  int order_w = text_w(mdc, A.f_body, A.compact ? L"Seq" : L"Sequential") + S(42);
  int type_w = text_w(mdc, A.f_body, L"Keystrokes");
  int type_w2 = text_w(mdc, A.f_body, L"Clipboard");
  if (type_w2 > type_w) type_w = type_w2;
  type_w += S(40);
  int shift_w = text_w(mdc, A.f_body, L"Shift+Enter") + S(28);
  int focus_w = text_w(mdc, A.f_body, L"Focus Lock") + S(28);
  int startup_w = text_w(mdc, A.f_body, L"Start with Windows") + S(28);
  int tray_w = text_w(mdc, A.f_body, L"Tray") + S(28);
  int click_w = text_w(mdc, A.f_body, L"Click steps (32)") + S(28);
  int auto_w = text_w(mdc, A.f_body, L"Auto-stop") + S(28);
  int after_w = text_w(mdc, A.f_sub, L"After") + S(4);
  int msgs_w = text_w(mdc, A.f_sub, L"Messages") + S(4);
  /* "Resume" is the longest hotkey label; measure in the font that draws it. */
  int hot_label_w = text_w(mdc, A.f_body, L"Resume") + S(16);
  ReleaseDC(A.hwnd, mdc);
  int gap2 = S(6);
  int stop_val_w = A.compact ? S(34) : S(38);
  int row4_gap = A.compact ? S(4) : S(6);
  /* Row 2 now carries order, typing mode and Click steps together. */
  int row2_w = order_w + type_w + click_w + 2 * gap2;
  /* Four toggles share one row; size the panel so none of them can collide. */
  int toggle_row_w = shift_w + focus_w + startup_w + tray_w + gap2 * 3;
  int autostop_w = auto_w + S(8) + after_w + row4_gap + stop_val_w +
      row4_gap + unit_w + S(8) + stop_val_w + S(8) + msgs_w;
  /* Row 4 is Auto-stop only now that Click steps moved up to row 2. */
  int row4_w = autostop_w;
  /* Minimum width every control needs, measured in the fonts we draw with. */
  int min_left_w = field_w + second_offset + field_w + unit_gap + unit_w;
  if (min_left_w < row2_w) min_left_w = row2_w;
  if (min_left_w < toggle_row_w) min_left_w = toggle_row_w;
  if (min_left_w < row4_w) min_left_w = row4_w;
  /* The hotkey side needs only its labels plus a usable keycap. */
  int min_right_w = hot_label_w + S(12) + (A.compact ? S(70) : S(90));
  int avail = W - 2 * m - 2 * pad - gap;
  BOOL side_by_side = avail >= min_left_w + min_right_w;
  int run_w;
  if (side_by_side) {
    /* Absorb up to 60% of the slack so the panel adapts to any window width
       instead of sitting at a fixed size. */
    int slack = avail - min_left_w - min_right_w;
    run_w = min_left_w + slack * 3 / 5;
    int cap = min_left_w + S(120);
    if (run_w > cap) run_w = cap;
  } else {
    run_w = avail;
  }
  if (run_w < min_left_w) run_w = min_left_w;
  int hint_h = A.compact ? S(16) : S(18);
  int hint_gap = A.compact ? S(8) : S(10);
  int field_gap = A.compact ? S(10) : S(12);
  int row_gap = A.compact ? S(8) : S(10);
  /* RUN/HOTKEYS section headers removed for a cleaner panel. */
  int run_top = 0;
  int group_h = run_top + label_h + field_gap +
      field_h + row_gap + field_h + row_gap + field_h + row_gap +
      field_h + S(14);
  int card_h = pad * 2 + (side_by_side ? group_h : group_h * 2 + gap);
  int card_y = prog_y - bottom_gap - card_h;
  int text_h = card_y - outer - text_y;
  if (text_h < S(40)) text_h = S(40);

  int editor_right = W - m;
  int editor_bottom = text_y + text_h;
  set_rect(&A.rc_editor, m, text_y, editor_right, editor_bottom);
  /* Keep children >=2px inside the frame so they never touch border/corners. */
  {
    int inset = S(3);
    if (inset < 2) inset = 2;
    set_rect(&A.rc_gutter, m + inset, text_y + inset, m + gutter_w, editor_bottom - inset);
    set_rect(&A.rc_text, m + gutter_w + 1, text_y + inset, editor_right - inset, editor_bottom - inset);
  }
  MoveWindow(A.gutter, A.rc_gutter.left, A.rc_gutter.top,
      A.rc_gutter.right - A.rc_gutter.left, A.rc_gutter.bottom - A.rc_gutter.top, TRUE);
  MoveWindow(A.text, A.rc_text.left, A.rc_text.top,
      A.rc_text.right - A.rc_text.left, A.rc_text.bottom - A.rc_text.top, TRUE);
  sync_editor_scrollbar(TRUE);

  if (A.find_open) {
    int bw = A.compact ? S(46) : S(54);
    int bgap = S(6);
    set_rect(&A.rc_find_close, A.rc_find.right - bw, A.rc_find.top,
        A.rc_find.right, A.rc_find.bottom);
    set_rect(&A.rc_find_next, A.rc_find_close.left - bgap - bw, A.rc_find.top,
        A.rc_find_close.left - bgap, A.rc_find.bottom);
    set_rect(&A.rc_find_prev, A.rc_find_next.left - bgap - bw, A.rc_find.top,
        A.rc_find_next.left - bgap, A.rc_find.bottom);
    set_rect(&A.rc_find_edit, A.rc_find.left + S(46), A.rc_find.top + 1,
        A.rc_find_prev.left - bgap, A.rc_find.bottom - 1);
    if (A.rc_find_edit.right < A.rc_find_edit.left)
      A.rc_find_edit.right = A.rc_find_edit.left;
    MoveWindow(A.find_edit, A.rc_find_edit.left, A.rc_find_edit.top,
        A.rc_find_edit.right - A.rc_find_edit.left,
        A.rc_find_edit.bottom - A.rc_find_edit.top, TRUE);
    MoveWindow(A.find_prev, A.rc_find_prev.left, A.rc_find_prev.top,
        A.rc_find_prev.right - A.rc_find_prev.left,
        A.rc_find_prev.bottom - A.rc_find_prev.top, TRUE);
    MoveWindow(A.find_next, A.rc_find_next.left, A.rc_find_next.top,
        A.rc_find_next.right - A.rc_find_next.left,
        A.rc_find_next.bottom - A.rc_find_next.top, TRUE);
    MoveWindow(A.find_close, A.rc_find_close.left, A.rc_find_close.top,
        A.rc_find_close.right - A.rc_find_close.left,
        A.rc_find_close.bottom - A.rc_find_close.top, TRUE);
    ShowWindow(A.find_edit, SW_SHOW);
    ShowWindow(A.find_prev, SW_SHOW);
    ShowWindow(A.find_next, SW_SHOW);
    ShowWindow(A.find_close, SW_SHOW);
  } else {
    ShowWindow(A.find_edit, SW_HIDE);
    ShowWindow(A.find_prev, SW_HIDE);
    ShowWindow(A.find_next, SW_HIDE);
    ShowWindow(A.find_close, SW_HIDE);
  }

  set_rect(&A.rc_card, m, card_y, W - m, card_y + card_h);
  {
    int inner_left = A.rc_card.left + pad;
    int inner_right = A.rc_card.right - pad;
    int inner_top = A.rc_card.top + pad;
    int inner_bottom = A.rc_card.bottom - pad;
    if (side_by_side) {
      int msg_right = inner_left + run_w;
      set_rect(&A.rc_msg, inner_left, inner_top, msg_right, inner_bottom);
      set_rect(&A.rc_hot, msg_right + gap, inner_top, inner_right, inner_bottom);
    } else {
      set_rect(&A.rc_msg, inner_left, inner_top, inner_right, inner_top + group_h);
      set_rect(&A.rc_hot, inner_left, A.rc_msg.bottom + gap,
          inner_right, A.rc_msg.bottom + gap + group_h);
    }
  }

  int panel_w = A.rc_msg.right - A.rc_msg.left;
  int chk_w = text_w(mdc, A.f_body, L"Infinite") + S(34);
  if (chk_w < (A.compact ? S(74) : S(86))) chk_w = A.compact ? S(74) : S(86);
  int fy = A.rc_msg.top + run_top + label_h + field_gap;
  set_rect(&A.rc_loops, A.rc_msg.left, fy, A.rc_msg.left + field_w, fy + field_h);
  set_rect(&A.rc_inf, A.rc_loops.right + S(14), fy, A.rc_loops.right + S(14) + chk_w, fy + field_h);
  int delay_x = A.rc_inf.right + S(24);
  set_rect(&A.rc_seconds, delay_x, fy, delay_x + field_w, fy + field_h);
  set_rect(&A.rc_unit, A.rc_seconds.right + unit_gap, fy,
      A.rc_seconds.right + unit_gap + unit_w, fy + field_h);
  /* Vertically center the single-line edit inside its field for natural alignment. */
  int num_h = S(18);
  if (num_h > (field_h - 2)) num_h = field_h - 2;
  int num_y1 = A.rc_loops.top + (field_h - num_h) / 2;
  MoveWindow(A.edit_loops, A.rc_loops.left + 1, num_y1,
      A.rc_loops.right - A.rc_loops.left - 2, num_h, TRUE);
  MoveWindow(A.edit_seconds, A.rc_seconds.left + 1, num_y1,
      A.rc_seconds.right - A.rc_seconds.left - 2, num_h, TRUE);
  MoveWindow(A.unit, A.rc_unit.left, A.rc_unit.top,
      A.rc_unit.right - A.rc_unit.left, A.rc_unit.bottom - A.rc_unit.top, TRUE);
  MoveWindow(A.chk_inf, A.rc_inf.left, A.rc_inf.top,
      chk_w, field_h, TRUE);

  int ry = fy + field_h + row_gap;
  /* Row 2 holds order, typing mode and Click steps together; distribute slack
     with a sane cap so all three fit without clashing at any DPI/width. */
  int row2_spare = panel_w - (order_w + type_w + click_w);
  int row2_gap = gap2;
  if (row2_spare > 2 * gap2) row2_gap = row2_spare / 2;
  if (row2_gap > gap2 + S(20)) row2_gap = gap2 + S(20);
  set_rect(&A.rc_order, A.rc_msg.left, ry,
      A.rc_msg.left + order_w, ry + field_h);
  set_rect(&A.rc_typing, A.rc_order.right + row2_gap, ry,
      A.rc_order.right + row2_gap + type_w, ry + field_h);
  set_rect(&A.rc_clicks, A.rc_typing.right + row2_gap, ry,
      A.rc_typing.right + row2_gap + click_w, ry + field_h);
  MoveWindow(A.btn_order, A.rc_order.left, A.rc_order.top,
      A.rc_order.right - A.rc_order.left, A.rc_order.bottom - A.rc_order.top, TRUE);
  MoveWindow(A.btn_typing, A.rc_typing.left, A.rc_typing.top,
      A.rc_typing.right - A.rc_typing.left, A.rc_typing.bottom - A.rc_typing.top, TRUE);
  MoveWindow(A.btn_clicks, A.rc_clicks.left, A.rc_clicks.top,
      A.rc_clicks.right - A.rc_clicks.left, A.rc_clicks.bottom - A.rc_clicks.top, TRUE);

  int ry2 = ry + field_h + row_gap;
  int tray_w2 = tray_w;
  /* Row 3: on/off toggles grouped together. Spread the slack evenly so the
     row adapts to the panel width without ever colliding. */
  int toggle_gap = gap2;
  if (panel_w > toggle_row_w) toggle_gap = gap2 + (panel_w - toggle_row_w) / 3;
  if (toggle_gap > S(22)) toggle_gap = S(22);
  set_rect(&A.rc_shift, A.rc_msg.left, ry2, A.rc_msg.left + shift_w, ry2 + field_h);
  set_rect(&A.rc_focus, A.rc_shift.right + toggle_gap, ry2,
      A.rc_shift.right + toggle_gap + focus_w, ry2 + field_h);
  set_rect(&A.rc_boot, A.rc_focus.right + toggle_gap, ry2,
      A.rc_focus.right + toggle_gap + startup_w, ry2 + field_h);
  set_rect(&A.rc_tray, A.rc_boot.right + toggle_gap, ry2,
      A.rc_boot.right + toggle_gap + tray_w2, ry2 + field_h);
  MoveWindow(A.chk_shift, A.rc_shift.left, A.rc_shift.top,
      A.rc_shift.right - A.rc_shift.left, A.rc_shift.bottom - A.rc_shift.top, TRUE);
  MoveWindow(A.chk_focus, A.rc_focus.left, A.rc_focus.top,
      A.rc_focus.right - A.rc_focus.left, A.rc_focus.bottom - A.rc_focus.top, TRUE);
  MoveWindow(A.chk_startup, A.rc_boot.left, A.rc_boot.top,
      A.rc_boot.right - A.rc_boot.left, A.rc_boot.bottom - A.rc_boot.top, TRUE);
  MoveWindow(A.chk_tray, A.rc_tray.left, A.rc_tray.top,
      A.rc_tray.right - A.rc_tray.left, A.rc_tray.bottom - A.rc_tray.top, TRUE);

  int ry3 = ry2 + field_h + row_gap;
  /* Row 4: Auto-stop controls only (Click steps moved up to row 2). */
  set_rect(&A.rc_autostop, A.rc_msg.left, ry3,
      A.rc_msg.left + auto_w, ry3 + field_h);
  int mins_x = A.rc_autostop.right + S(8) + after_w + row4_gap;
  set_rect(&A.rc_stop_mins, mins_x, ry3, mins_x + stop_val_w, ry3 + field_h);
  int stop_unit_x = A.rc_stop_mins.right + row4_gap;
  set_rect(&A.rc_stop_unit, stop_unit_x, ry3, stop_unit_x + unit_w, ry3 + field_h);
  int msgs_x = A.rc_stop_unit.right + S(8);
  set_rect(&A.rc_stop_msgs, msgs_x, ry3, msgs_x + stop_val_w, ry3 + field_h);
  MoveWindow(A.chk_autostop, A.rc_autostop.left, A.rc_autostop.top,
      A.rc_autostop.right - A.rc_autostop.left, A.rc_autostop.bottom - A.rc_autostop.top, TRUE);
  int num_y2 = A.rc_stop_mins.top + (field_h - num_h) / 2;
  MoveWindow(A.edit_stop_mins, A.rc_stop_mins.left + 1, num_y2,
      A.rc_stop_mins.right - A.rc_stop_mins.left - 2, num_h, TRUE);
  MoveWindow(A.stop_unit, A.rc_stop_unit.left, A.rc_stop_unit.top,
      A.rc_stop_unit.right - A.rc_stop_unit.left,
      A.rc_stop_unit.bottom - A.rc_stop_unit.top, TRUE);
  MoveWindow(A.edit_stop_msgs, A.rc_stop_msgs.left + 1, num_y2,
      A.rc_stop_msgs.right - A.rc_stop_msgs.left - 2, num_h, TRUE);
  center_numeric_edit(A.edit_loops);
  center_numeric_edit(A.edit_seconds);
  center_numeric_edit(A.edit_stop_mins);
  center_numeric_edit(A.edit_stop_msgs);

  /* HOTKEYS: stacked vertical rows (label left, keycap button right). */
  int hot_row_h = A.compact ? S(24) : S(28);
  int hot_row_gap = A.compact ? S(6) : S(8);
  int hot_block_h = hot_row_h * 4 + hot_row_gap * 3;
  int hot_block_top = A.rc_hot.top +
      (A.rc_hot.bottom - A.rc_hot.top - hot_block_h) / 2;
  if (hot_block_top < A.rc_hot.top) hot_block_top = A.rc_hot.top;
  set_rect(&A.rc_hot_group, A.rc_hot.left, hot_block_top, A.rc_hot.right, hot_block_top);
  SetRectEmpty(&A.rc_hot_labels);
  SetRectEmpty(&A.rc_hot_hint);
  int keycap_left = A.rc_hot.left + hot_label_w + S(12);
  int keycap_right = A.rc_hot.right;
  int hy = hot_block_top;
  RECT *hot_rects_arr[4] = { &A.rc_hot_start, &A.rc_hot_stop, &A.rc_hot_pause, &A.rc_hot_resume };
  HWND hot_hwnds[4] = { A.btn_hot_start, A.btn_hot_stop, A.btn_hot_pause, A.btn_hot_resume };
  for (int i = 0; i < 4; i++) {
    set_rect(hot_rects_arr[i], keycap_left, hy, keycap_right, hy + hot_row_h);
    MoveWindow(hot_hwnds[i], hot_rects_arr[i]->left, hot_rects_arr[i]->top,
        hot_rects_arr[i]->right - hot_rects_arr[i]->left,
        hot_rects_arr[i]->bottom - hot_rects_arr[i]->top, TRUE);
    hy += hot_row_h + hot_row_gap;
  }
  /* store label area in rc_hot_labels for paint */
  set_rect(&A.rc_hot_labels, A.rc_hot.left, hot_block_top, keycap_left - S(8), hot_block_top + hot_block_h);

  set_rect(&A.rc_msg_hint, A.rc_msg.left, ry3 + field_h + hint_gap,
      A.rc_msg.right, ry3 + field_h + hint_gap + hint_h);

  /* Progress bar hidden (activity status bar removed). */
  set_rect(&A.rc_progress, m, H - m, W - m, H - m);
  MoveWindow(A.progress, A.rc_progress.left, A.rc_progress.top, 0, 0, TRUE);
  SetRectEmpty(&A.rc_status);

  refresh_hotkey_labels();
  refresh_pool_label();
  refresh_run_options();
  InvalidateRect(A.hwnd, NULL, FALSE);
}

/* ---------- undo history ---------- */
static void history_push_to(wchar_t **stack, int *n, const wchar_t *text) {
  wchar_t *copy = _wcsdup(text ? text : L"");
  if (!copy) return;
  if (*n >= HIST_MAX) {
    free(stack[0]);
    memmove(&stack[0], &stack[1], (HIST_MAX - 1) * sizeof(wchar_t *));
    (*n)--;
  }
  stack[(*n)++] = copy;
}

static void history_free_all(wchar_t **stack, int *n) {
  for (int i = 0; i < *n; i++) free(stack[i]);
  *n = 0;
}

static void history_reset(void) {
  history_free_all(A.hist, &A.hist_n);
  history_free_all(A.redo, &A.redo_n);
  wchar_t *cur = A.text ? window_text(A.text) : NULL;
  history_push_to(A.hist, &A.hist_n, cur ? cur : L"");
  free(cur);
}

static void history_capture(void) {
  if (!A.text) return;
  wchar_t *cur = window_text(A.text);
  if (!cur) return;
  if (A.hist_n == 0 ||
      wcscmp(cur, A.hist[A.hist_n - 1]) != 0) {
    history_push_to(A.hist, &A.hist_n, cur);
    history_free_all(A.redo, &A.redo_n);
  }
  free(cur);
}

static void history_schedule(void) {
  if (A.hist_suspend || !A.hwnd) return;
  SetTimer(A.hwnd, 5, 700, NULL);
}

static void history_apply(const wchar_t *text) {
  if (!A.text) return;
  A.hist_suspend = TRUE;
  SetWindowTextW(A.text, text ? text : L"");
  A.hist_suspend = FALSE;
  int n = GetWindowTextLengthW(A.text);
  SendMessageW(A.text, EM_SETSEL, (WPARAM)n, (LPARAM)n);
  update_count();
  InvalidateRect(A.text, NULL, TRUE);
}

static BOOL history_undo(void) {
  if (!A.text) return FALSE;
  history_capture();
  if (A.hist_n < 2) {
    set_status(L"Nothing to undo.", TONE_MUTED);
    return FALSE;
  }
  history_push_to(A.redo, &A.redo_n, A.hist[A.hist_n - 1]);
  free(A.hist[A.hist_n - 1]);
  A.hist_n--;
  history_apply(A.hist[A.hist_n - 1]);
  set_status(L"Undo.", TONE_MUTED);
  return TRUE;
}

static BOOL history_redo(void) {
  if (!A.text || A.redo_n == 0) {
    set_status(L"Nothing to redo.", TONE_MUTED);
    return FALSE;
  }
  wchar_t *state = A.redo[--A.redo_n];
  history_push_to(A.hist, &A.hist_n, state);
  history_apply(state);
  free(state);
  set_status(L"Redo.", TONE_MUTED);
  return TRUE;
}

/* Automatic local snapshot taken before a destructive edit (clear, paste,
   import) so the previous text can always be recovered by hand. */
static void snapshot_write(const wchar_t *reason, const wchar_t *text) {
  if (!text || !text[0]) return;
  wchar_t dir[MAX_PATH], snap[MAX_PATH], stamp[80];
  config_dir(dir, MAX_PATH);
  StringCchPrintfW(snap, MAX_PATH, L"%s\\snapshots", dir);
  CreateDirectoryW(snap, NULL);
  SYSTEMTIME st;
  GetLocalTime(&st);
  StringCchPrintfW(stamp, 80, L"%04d%02d%02d-%02d%02d%02d-%03d",
      st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
      st.wMilliseconds);
  wchar_t path[MAX_PATH];
  StringCchPrintfW(path, MAX_PATH, L"%s\\%s-%s.txt", snap, stamp,
      reason && reason[0] ? reason : L"edit");
  file_write_utf8(path, text);
}

/* ---------- find bar ---------- */
static void find_open_bar(void) {
  if (!A.text || A.find_open) {
    if (A.find_edit) SetFocus(A.find_edit);
    return;
  }
  A.find_open = TRUE;
  layout();
  SetFocus(A.find_edit);
  SendMessageW(A.find_edit, EM_SETSEL, 0, -1);
  set_status(L"Search the Message Pool. Enter finds the next match, Esc closes.",
      TONE_MUTED);
}

static void find_close_bar(void) {
  if (!A.find_open) return;
  A.find_open = FALSE;
  if (A.find_edit) SetWindowTextW(A.find_edit, L"");
  layout();
  SetFocus(A.text);
}

static int find_match_fwd(const wchar_t *buf, int len, const wchar_t *q,
    int qn, int from) {
  if (from < 0) from = 0;
  for (int i = from; i + qn <= len; i++) {
    int j = 0;
    while (j < qn && towlower(buf[i + j]) == towlower(q[j])) j++;
    if (j == qn) return i;
  }
  return -1;
}

static int find_match_back(const wchar_t *buf, int len, const wchar_t *q,
    int qn, int from) {
  if (from > len - qn) from = len - qn;
  for (int i = from; i >= 0; i--) {
    int j = 0;
    while (j < qn && towlower(buf[i + j]) == towlower(q[j])) j++;
    if (j == qn) return i;
  }
  return -1;
}

static void find_do(int direction) {
  if (!A.text || !A.find_edit) return;
  wchar_t q[256];
  GetWindowTextW(A.find_edit, q, 256);
  if (!q[0]) {
    set_status(L"Type something to find.", TONE_MUTED);
    return;
  }
  int len = GetWindowTextLengthW(A.text);
  if (len <= 0) {
    set_status(L"The Message Pool is empty.", TONE_MUTED);
    return;
  }
  wchar_t *buf = malloc(((size_t)len + 1) * sizeof(wchar_t));
  if (!buf) return;
  GetWindowTextW(A.text, buf, len + 1);
  int qn = (int)wcslen(q);
  DWORD sel_start = 0, sel_end = 0;
  SendMessageW(A.text, EM_GETSEL, (WPARAM)&sel_start, (LPARAM)&sel_end);
  int found;
  if (direction >= 0) {
    found = find_match_fwd(buf, len, q, qn, (int)sel_end);
    if (found < 0) found = find_match_fwd(buf, len, q, qn, 0);
  } else {
    found = find_match_back(buf, len, q, qn, (int)sel_start - 1);
    if (found < 0) found = find_match_back(buf, len, q, qn, len - qn);
  }
  free(buf);
  if (found < 0) {
    wchar_t msg[300];
    StringCchPrintfW(msg, 300, L"No matches for \"%s\".", q);
    set_status(msg, TONE_WARN);
    return;
  }
  SendMessageW(A.text, EM_SETSEL, (WPARAM)found, (LPARAM)(found + qn));
  SendMessageW(A.text, EM_SCROLLCARET, 0, 0);
  InvalidateRect(A.text, NULL, FALSE);
}

static LRESULT CALLBACK find_edit_proc(HWND hwnd, UINT msg, WPARAM wp,
    LPARAM lp, UINT_PTR id, DWORD_PTR ref) {
  (void)id; (void)ref;
  if (msg == WM_KEYDOWN) {
    if (wp == VK_RETURN) {
      find_do((GetKeyState(VK_SHIFT) & 0x8000) ? -1 : 1);
      return 0;
    }
    if (wp == VK_ESCAPE) {
      find_close_bar();
      return 0;
    }
  }
  if (msg == WM_CHAR && (wp == VK_RETURN || wp == VK_ESCAPE)) return 0;
  if (msg == WM_NCDESTROY) RemoveWindowSubclass(hwnd, find_edit_proc, id);
  return DefSubclassProc(hwnd, msg, wp, lp);
}

static int gutter_glyph_height(void);

/* Custom DirectWrite EDIT paint: single-pass background, selection, wrapped
   visual rows and caret. EDIT still owns all text state, scrolling, IME and
   EM_POSFROMCHAR layout queries; this pass only renders its exact glyph rows. */
#define EDITOR_CARET_TIMER 0x4544
static BOOL g_editor_caret_hidden = FALSE;
static BOOL g_editor_caret_on = TRUE;
static RECT g_editor_caret_rc = { 0, 0, 0, 0 };

static void editor_caret_invalidate(HWND hwnd) {
  POINT cp;
  if (!GetCaretPos(&cp)) return;
  int lh = gutter_glyph_height();
  RECT cur = { cp.x - S(1), cp.y - S(2), cp.x + S(2), cp.y + lh + S(2) };
  RECT rc = g_editor_caret_rc;
  g_editor_caret_rc = cur;
  if (rc.left < rc.right && rc.top < rc.bottom) UnionRect(&rc, &rc, &cur);
  else rc = cur;
  InvalidateRect(hwnd, &rc, FALSE);
}

static void editor_paint(HWND hwnd, HDC dc) {
  RECT cr;
  GetClientRect(hwnd, &cr);
  if (cr.right <= cr.left || cr.bottom <= cr.top) return;
  d2_begin(dc);
  BlurtD2DRT *rt = (BlurtD2DRT *)g_d2d_rt;
  D2D1_RECT_F bg = { 0.0f, 0.0f, (float)cr.right, (float)cr.bottom };
  rt->lpVtbl->FillRectangle(rt, &bg, d2_brush(CLR_PANEL));

  int len = GetWindowTextLengthW(hwnd);
  int first = (int)SendMessageW(hwnd, EM_GETFIRSTVISIBLELINE, 0, 0);
  int count = (int)SendMessageW(hwnd, EM_GETLINECOUNT, 0, 0);
  DWORD sel_a = 0, sel_b = 0;
  SendMessageW(hwnd, EM_GETSEL, (WPARAM)&sel_a, (LPARAM)&sel_b);
  int line_h = gutter_glyph_height() + S(4);
  POINT cp = { 0, 0 };
  BOOL has_cp = GetCaretPos(&cp);
  wchar_t *buf = NULL;
  if (len > 0 && len <= 512000) {
    buf = (wchar_t *)malloc(((size_t)len + 1) * sizeof(wchar_t));
    if (buf) {
      int n = GetWindowTextW(hwnd, buf, len + 1);
      if (n > 0) len = n;
      else { free(buf); buf = NULL; len = 0; }
    }
  }
  if (first < 0) first = 0;
  for (int vis = first; vis < count; vis++) {
    int idx = (int)SendMessageW(hwnd, EM_LINEINDEX, (WPARAM)vis, 0);
    if (idx < 0) continue;
    LRESULT pos = SendMessageW(hwnd, EM_POSFROMCHAR, (WPARAM)idx, 0);
    if (pos == -1) continue;
    int x = (short)LOWORD(pos), y = (short)HIWORD(pos);
    if (y >= cr.bottom) break;
    if (y + line_h <= 0) continue;
    int next = (vis + 1 < count)
        ? (int)SendMessageW(hwnd, EM_LINEINDEX, (WPARAM)(vis + 1), 0) : -1;
    int end = (next > idx && next <= len) ? next : len;
    if (end < idx) end = idx;
    if (end > idx && buf) {
      int slo = ((int)sel_a > idx) ? (int)sel_a : idx;
      int shi = ((int)sel_b < end) ? (int)sel_b : end;
      if (slo < shi) {
        LRESULT pl = SendMessageW(hwnd, EM_POSFROMCHAR, (WPARAM)slo, 0);
        LRESULT pr = (shi < end)
            ? SendMessageW(hwnd, EM_POSFROMCHAR, (WPARAM)shi, 0) : -1;
        int xl = (pl != -1) ? (short)LOWORD(pl) : x;
        int xr = (pr != -1) ? (short)LOWORD(pr)
            : (x + text_w(dc, A.f_mono, buf + idx));
        if (xr < xl) xr = xl;
        if (xr > cr.right - S(2)) xr = cr.right - S(2);
        D2D1_RECT_F sr = { (float)xl, (float)y, (float)xr,
                           (float)(y + line_h) };
        rt->lpVtbl->FillRectangle(rt, &sr,
            d2_brush(mix_color(CLR_ACCENT, CLR_PANEL, 68)));
      }
      d2_draw_span(dc, buf + idx, end - idx, x, y,
          cr.right - x, line_h, CLR_TEXT);
    }
  }
  free(buf);
  if (has_cp && g_editor_caret_on && GetFocus() == hwnd) {
    int caret_h = gutter_glyph_height();
    D2D1_RECT_F car = { (float)cp.x, (float)cp.y,
                        (float)cp.x + 1.0f, (float)(cp.y + caret_h) };
    rt->lpVtbl->FillRectangle(rt, &car, d2_brush(CLR_ACCENT));
  }
  d2_end();
}

static LRESULT CALLBACK editor_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
    UINT_PTR id, DWORD_PTR ref) {
  (void)ref;
  if (msg == WM_SETFOCUS) {
    LRESULT r = DefSubclassProc(hwnd, msg, wp, lp);
    if (!g_editor_caret_hidden) { HideCaret(hwnd); g_editor_caret_hidden = TRUE; }
    g_editor_caret_on = TRUE;
    SetTimer(hwnd, EDITOR_CARET_TIMER, 500, NULL);
    editor_caret_invalidate(hwnd);
    return r;
  }
  if (msg == WM_KILLFOCUS) {
    if (g_editor_caret_hidden) { ShowCaret(hwnd); g_editor_caret_hidden = FALSE; }
    KillTimer(hwnd, EDITOR_CARET_TIMER);
    InvalidateRect(hwnd, NULL, FALSE);
    return DefSubclassProc(hwnd, msg, wp, lp);
  }
  if (msg == WM_TIMER && wp == EDITOR_CARET_TIMER) {
    g_editor_caret_on = !g_editor_caret_on;
    editor_caret_invalidate(hwnd);
    return 0;
  }
  if (msg == WM_PAINT) {
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(hwnd, &ps);
    editor_paint(hwnd, dc);
    EndPaint(hwnd, &ps);
    return 0;
  }
  if (msg == WM_KEYDOWN) {
    BOOL ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    if (ctrl && (wp == L'F' || wp == L'f')) {
      find_open_bar();
      return 0;
    }
    if (ctrl && (wp == L'Z' || wp == L'z')) {
      if (GetKeyState(VK_SHIFT) & 0x8000) history_redo();
      else history_undo();
      return 0;
    }
    if (ctrl && (wp == L'Y' || wp == L'y')) {
      history_redo();
      return 0;
    }
  }
  /* WM_CHAR, WM_KEYDOWN and WM_VSCROLL belong to the EDIT control: pass them
     through with no extra InvalidateRect/RedrawWindow after default rendering.
     Only caret-settled notifications refresh the gutter, never the EDIT body. */
  if (msg == WM_KEYUP || msg == WM_LBUTTONUP || msg == WM_LBUTTONDOWN) {
    LRESULT r = DefSubclassProc(hwnd, msg, wp, lp);
    editor_caret_invalidate(hwnd);
    if (A.gutter) InvalidateRect(A.gutter, NULL, FALSE);
    return r;
  }
  if (msg == WM_VSCROLL || msg == WM_MOUSEWHEEL || msg == WM_HSCROLL) {
    LRESULT r = DefSubclassProc(hwnd, msg, wp, lp);
    editor_caret_invalidate(hwnd);
    if (A.gutter) InvalidateRect(A.gutter, NULL, FALSE);
    return r;
  }
  if (msg == WM_ERASEBKGND) return 1; /* editor_paint fills its own surface */
  if (msg == WM_NCDESTROY) {
    if (g_editor_caret_hidden) { ShowCaret(hwnd); g_editor_caret_hidden = FALSE; }
    KillTimer(hwnd, EDITOR_CARET_TIMER);
    RemoveWindowSubclass(hwnd, editor_proc, id);
  }
  return DefSubclassProc(hwnd, msg, wp, lp);
}

/* ---------- painting ---------- */
/* A clean pill switch for the Start with Windows setting. Borderless,
   supersampled shapes keep the track and knob smooth at every DPI. */
static void paint(HDC dc, RECT client) {
  int gl = A.compact ? S(10) : S(16);
  int vo = A.compact ? S(2) : S(6);
  int label_draw_h = S(17);
  int sep = A.compact ? S(6) : S(8);
  fill_rect(dc, client, brush_bg());

  /* Header: no wordmark and no version label. The live status pill sits at the
     right where the version text used to be. */
  SetRectEmpty(&A.rc_title);
  SetRectEmpty(&A.rc_logo);

  wchar_t state_label[96];
  if (A.running && !A.paused && A.run_pass > 0 && A.run_line_total > 0) {
    if (A.run_infinite)
      StringCchPrintfW(state_label, 96, L"Running \x00B7 loop %d \x00B7 line %d/%d",
          A.run_pass, A.active_line, A.run_line_total);
    else
      StringCchPrintfW(state_label, 96, L"Running \x00B7 loop %d/%d \x00B7 line %d/%d",
          A.run_pass, A.run_loops, A.active_line, A.run_line_total);
  } else {
    StringCchCopyW(state_label, 96, A.state);
  }

  /* One AA capsule with a CLR_PANEL fill and inset CLR_BORDER stroke from the
     shared widget helper. The 0.5px inset is inside aa_widget, so the curved
     ends cannot clip or double-step at any DPI. */
  int pill_h = A.compact ? S(19) : S(22);
  int pill_top = A.rc_header.top +
      (A.rc_header.bottom - A.rc_header.top - pill_h) / 2;
  if (pill_top < A.rc_header.top + S(3)) pill_top = A.rc_header.top + S(3);
  if (pill_top + pill_h > A.rc_header.bottom - S(3))
    pill_top = A.rc_header.bottom - S(3) - pill_h;
  int pill_pad = S(10), dot_d = S(6), dot_gap = S(7), pill_pad_r = S(12);

  /* Status pill sits left of the nav cluster (nav rects are set by layout()). */
  int nav_anchor = A.rc_nav_left.left;
  if (nav_anchor <= A.rc_header.left) nav_anchor = A.rc_header.right - S(2);
  int max_pill_w = (nav_anchor - S(8)) - (A.rc_header.left + S(2));
  if (max_pill_w < S(52)) max_pill_w = S(52);
  int badge_w = pill_pad + dot_d + dot_gap +
      text_w(dc, A.f_chip, state_label) + pill_pad_r;
  if (badge_w > max_pill_w) badge_w = max_pill_w;
  if (badge_w < S(52)) badge_w = S(52);
  if (badge_w > max_pill_w) badge_w = max_pill_w;
  int badge_right = nav_anchor - S(8);
  int badge_x = badge_right - badge_w;
  if (badge_x < A.rc_header.left + S(2)) {
    badge_x = A.rc_header.left + S(2);
    badge_w = badge_right - badge_x;
  }
  RECT badge = { badge_x, pill_top, badge_right, pill_top + pill_h };
  A.rc_badge = badge;
  /* Keep the old version hotspot as the About popup anchor/click target. */
  A.rc_version = badge;

  COLORREF pill_ink, pill_dot;
  if (A.state_tone == TONE_OK) {
    pill_ink = mix_color(CLR_TEXT, CLR_OK, 30);
    pill_dot = CLR_OK;
  } else if (A.state_tone == TONE_WARN) {
    pill_ink = mix_color(CLR_TEXT, CLR_WARN, 30);
    pill_dot = CLR_WARN;
  } else if (A.state_tone == TONE_ERROR) {
    pill_ink = mix_color(CLR_TEXT, CLR_DANGER, 28);
    pill_dot = CLR_DANGER;
  } else if (A.state_tone == TONE_BUSY) {
    COLORREF violet = RGB(167, 160, 245);
    pill_ink = mix_color(CLR_TEXT, violet, 30);
    pill_dot = violet;
  } else {
    pill_ink = mix_color(CLR_TEXT, CLR_MUTED, 35);
    pill_dot = mix_color(CLR_MUTED, CLR_TEXT, 25);
  }
  pill_capsule(dc, badge, CLR_PANEL, CLR_BORDER);
  int dot_cy = (badge.top + badge.bottom) / 2;
  RECT pill_dot_rc = { badge.left + pill_pad, dot_cy - dot_d / 2,
                       badge.left + pill_pad + dot_d,
                       dot_cy - dot_d / 2 + dot_d };
  fill_circle(dc, pill_dot_rc, pill_dot);
  RECT state_text = { badge.left + pill_pad + dot_d + dot_gap, badge.top,
                      badge.right - pill_pad_r, badge.bottom };
  draw_str(dc, state_label, state_text, A.f_chip, pill_ink,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  /* Lifetime telemetry in the open header space (left of status pill). */
  {
    wchar_t stats[128];
    format_lifetime_stats(stats, 128);
    StringCchCopyW(A.stats_text, 128, stats);
    RECT sr = { A.rc_header.left + S(2), A.rc_header.top, badge_x - S(10), A.rc_header.bottom };
    if (sr.right < sr.left) sr.right = sr.left;
    A.rc_stats = sr;
    draw_str(dc, stats, sr, A.f_sub, CLR_FAINT,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
  }


  /* Every card is one single-pass GDI+ AA surface (10px radius, subtle 1px
     inset stroke), painted before its contents so no corner is overwritten. */
  aa_widget(dc, A.rc_toolbar, radius_card(), CLR_BG, CLR_PANEL, CLR_BORDER);

  if (A.find_open) {
    aa_widget(dc, A.rc_find, radius_card(), CLR_BG, CLR_PANEL2, CLR_BORDER);
    RECT flabel = { A.rc_find.left + S(10), A.rc_find.top,
                    A.rc_find.left + S(42), A.rc_find.bottom };
    draw_str(dc, L"Find", flabel, A.f_sub, CLR_MUTED,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  }

  aa_widget(dc, A.rc_editor, radius_card(), CLR_BG, CLR_PANEL, CLR_BORDER);
  /* Gutter separator: runs cleanly from top to bottom inner edge of editor. */
  vline(dc, A.rc_gutter.right, A.rc_editor.top + 1,
        A.rc_editor.bottom - A.rc_editor.top - 2, CLR_DIVIDER);

  aa_widget(dc, A.rc_card, radius_card(), CLR_BG, CLR_PANEL, CLR_BORDER);
  if (A.rc_hot.left > A.rc_msg.right) {
    vline(dc, (A.rc_msg.right + A.rc_hot.left) / 2, A.rc_card.top + sep,
          A.rc_card.bottom - A.rc_card.top - sep * 2, CLR_DIVIDER);
  } else if (A.rc_hot.top > A.rc_msg.bottom) {
    hline(dc, A.rc_card.left + sep, (A.rc_msg.bottom + A.rc_hot.top) / 2,
          A.rc_card.right - A.rc_card.left - sep * 2, CLR_DIVIDER);
  }

  int label_y = A.rc_loops.top - label_draw_h - S(2);
  if (label_y < A.rc_msg.top) label_y = A.rc_msg.top;
  RECT after = { A.rc_autostop.right + S(8), A.rc_stop_mins.top,
                 A.rc_stop_mins.left - S(3), A.rc_stop_mins.bottom };
  draw_str(dc, L"After", after, A.f_sub,
      A.autostop_on ? CLR_MUTED : CLR_FAINT,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  RECT msgsl = { A.rc_stop_msgs.right + S(8), A.rc_stop_msgs.top,
                 A.rc_msg.right, A.rc_stop_msgs.bottom };
  draw_str(dc, L"Messages", msgsl, A.f_sub,
      A.autostop_on ? CLR_MUTED : CLR_FAINT,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);

  RECT lr = { A.rc_msg.left, label_y, A.rc_loops.right, label_y + label_draw_h };
  draw_str(dc, L"Loops", lr, A.f_sub, CLR_MUTED, DT_LEFT | DT_TOP | DT_SINGLELINE);
  RECT sr = { A.rc_seconds.left, label_y, A.rc_seconds.right, label_y + label_draw_h };
  draw_str(dc, L"Delay", sr, A.f_sub, CLR_MUTED,
      DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);

  /* All four numeric inputs: 6px AA inset border over the child EDIT's plate. */
  aa_border(dc, A.rc_loops, radius_ctrl(), CLR_BORDER);
  aa_border(dc, A.rc_seconds, radius_ctrl(), CLR_BORDER);
  aa_border(dc, A.rc_stop_mins, radius_ctrl(), CLR_BORDER);
  aa_border(dc, A.rc_stop_msgs, radius_ctrl(), CLR_BORDER);

  const wchar_t *hot_names[4] = { L"Start", L"Stop", L"Pause", L"Resume" };
  int hot_ids[4] = { ID_HOT_START, ID_HOT_STOP, ID_HOT_PAUSE, ID_HOT_RESUME };
  RECT *hot_rects[4] = { &A.rc_hot_start, &A.rc_hot_stop,
                         &A.rc_hot_pause, &A.rc_hot_resume };
  for (int i = 0; i < 4; i++) {
    RECT label = { A.rc_hot.left, hot_rects[i]->top,
                   hot_rects[i]->left - S(12), hot_rects[i]->bottom };
    draw_str(dc, hot_names[i], label, A.f_body,
        A.capture == hot_ids[i] ? CLR_ACCENT : CLR_MUTED,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  }

  /* "0 delay = fastest possible." removed for a cleaner RUN panel. */
  BOOL hot_all = A.hot_start_ok && A.hot_stop_ok && A.hot_pause_ok && A.hot_resume_ok;
  const wchar_t *hot_hint = A.capture
      ? (A.compact ? L"Escape cancels" : L"Press a key. Escape cancels.")
      : (A.compact ? L"Click a key to change" : L"Click a hotkey to change.");
  draw_str(dc, hot_hint, A.rc_hot_hint, A.f_sub,
      A.capture ? CLR_ACCENT : (hot_all ? CLR_FAINT : CLR_WARN),
      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

}


static BOOL line_is_blank(int line, int idx) {
  int len = (int)SendMessageW(A.text, EM_LINELENGTH, (WPARAM)idx, 0);
  if (len <= 0) return TRUE;
  int cap = len > 512 ? 512 : len;
  wchar_t *buf = malloc(((size_t)cap + 1) * sizeof(wchar_t));
  if (!buf) return FALSE;
  buf[0] = (wchar_t)cap;
  int n = (int)SendMessageW(A.text, EM_GETLINE, (WPARAM)line, (LPARAM)buf);
  if (n > cap) n = cap;
  BOOL blank = TRUE;
  for (int i = 0; i < n; i++) {
    if (!iswspace(buf[i])) { blank = FALSE; break; }
  }
  free(buf);
  return blank;
}

/* Map a character index to its 1-based logical entry (newline-delimited).
   starts[] is sorted, so this is O(log n) per visible row. */
static int logical_entry_at(const int *starts, int nstarts, int idx) {
  int lo = 0, hi = nstarts - 1, ans = 0;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (starts[mid] <= idx) { ans = mid; lo = mid + 1; }
    else hi = mid - 1;
  }
  return ans + 1;
}

/* 1-based logical entry containing the caret (or the active run line), or 0
   for an empty buffer. Shared by the gutter painter and its change-detection
   signature so both agree; draw_line_numbers maps 0 to the single "1" row. */
static int active_logical_entry(void) {
  if (A.running && A.active_line > 0) return A.active_line;
  if (!A.text) return 0;
  DWORD sel = (DWORD)SendMessageW(A.text, EM_GETSEL, 0, 0);
  int caret = (int)LOWORD(sel);
  int len = GetWindowTextLengthW(A.text);
  if (len <= 0) return 0;
  wchar_t *buf = (wchar_t *)malloc(((size_t)len + 1) * sizeof(wchar_t));
  if (!buf) return 1;
  GetWindowTextW(A.text, buf, len + 1);
  int entry = 1;
  for (int i = 0; i < len && i < caret; i++) {
    if (buf[i] == L'\n') entry++;
  }
  free(buf);
  return entry;
}

/* Glyph height measured off-screen so paint DCs never carry GDI font state. */
static int gutter_glyph_height(void) {
  static int cached = 0, cached_dpi = 0;
  if (cached > 0 && cached_dpi == A.dpi) return cached;
  cached_dpi = A.dpi;
  HDC dc = GetDC(NULL);
  if (dc) {
    HGDIOBJ of = A.f_mono ? SelectObject(dc, A.f_mono) : NULL;
    TEXTMETRICW tm;
    if (GetTextMetricsW(dc, &tm) && tm.tmHeight > 0) cached = tm.tmHeight;
    if (of) SelectObject(dc, of);
    ReleaseDC(NULL, dc);
  }
  return cached > 0 ? cached : S(14);
}

/* Draw the 2px active-entry bar centered on the glyph box of any visible row
   of that entry, including wrapped continuation rows. */
static void draw_gutter_active_bar(HDC dc, RECT item, int y,
    const wchar_t *glyph, COLORREF bar) {
  (void)glyph;
  int gh = gutter_glyph_height();
  int gy = y + ((S(18) - gh) / 2);
  RECT br = { item.left + S(2), gy, item.left + S(2) + S(2), gy + gh };
  /* Small AA rounded bar for consistent crisp edges. */
  aa_widget(dc, br, S(1), CLR_PANEL, bar, bar);
}

static void draw_line_numbers(HDC dc, RECT item) {
  int count = (int)SendMessageW(A.text, EM_GETLINECOUNT, 0, 0); /* visual rows */
  int first = (int)SendMessageW(A.text, EM_GETFIRSTVISIBLELINE, 0, 0);
  RECT fmt;
  SendMessageW(A.text, EM_GETRECT, 0, (LPARAM)&fmt);
  int bottom = item.top + fmt.bottom;
  if (first < 0) first = 0;
  int text_len = A.text ? GetWindowTextLengthW(A.text) : 0;

  /* An empty EDIT has no character at EM_POSFROMCHAR(0), so the normal row loop
     would leave the gutter blank. Draw its single logical "1" explicitly with
     the active accent; active_logical_entry() reports 0 for this empty state. */
  if (text_len == 0) {
    int y = item.top + fmt.top;
    if (y < item.top) y = item.top;
    wchar_t num[32];
    StringCchPrintfW(num, 32, L"%d", 1);
    RECT r = { item.left, y, item.right - S(5), y + S(18) };
    COLORREF bar = ((GetFocus() == A.text) || A.running)
        ? CLR_ACCENT : mix_color(CLR_ACCENT, CLR_PANEL, 45);
    draw_gutter_active_bar(dc, item, y, num, bar);
    draw_str(dc, num, r, A.f_mono, CLR_ACCENT,
        DT_RIGHT | DT_TOP | DT_SINGLELINE);
    return;
  }

  /* Word wrap turns paragraphs into multiple visual rows. Build a compact map
     of newline-delimited logical entries once per paint, then label only the
     first visual row of each entry; wrapped rows get a subtle continuation dot. */
  wchar_t *buf = NULL;
  int *starts = NULL;
  unsigned char *blank = NULL;
  int buflen = 0, nstarts = 0;
  if (text_len >= 0 && text_len <= 512000) {
    buf = (wchar_t *)malloc(((size_t)text_len + 1) * sizeof(wchar_t));
    starts = (int *)malloc(((size_t)text_len + 2) * sizeof(int));
    blank = (unsigned char *)calloc((size_t)text_len + 2, 1);
    if (buf && starts && blank) {
      buflen = GetWindowTextW(A.text, buf, text_len + 1);
      if (buflen < 0) buflen = 0;
      buf[buflen] = 0;
      starts[0] = 0;
      blank[0] = TRUE;
      nstarts = 1;
      for (int k = 0; k < buflen; k++) {
        if (!iswspace(buf[k])) blank[nstarts - 1] = FALSE;
        if (buf[k] == L'\n') {
          if (nstarts < text_len + 2) {
            starts[nstarts] = k + 1;
            blank[nstarts] = TRUE;
            nstarts++;
          }
        }
      }
    } else {
      free(buf); free(starts); free(blank);
      buf = NULL; starts = NULL; blank = NULL;
    }
  }

  int hl_logical = active_logical_entry();

  for (int i = 0; first + i < count; i++) {
    int idx = (int)SendMessageW(A.text, EM_LINEINDEX, first + i, 0);
    if (idx < 0) continue;
    LRESULT pos = SendMessageW(A.text, EM_POSFROMCHAR, (WPARAM)idx, 0);
    if (pos == -1) continue;
    int y = item.top + (short)HIWORD(pos);
    if (y >= bottom) break;
    if (y + S(18) <= item.top) continue;

    BOOL continuation = FALSE;
    int logical = first + i + 1; /* fallback: visual row number */
    if (starts) {
      continuation = (idx > 0 && idx <= buflen && buf[idx - 1] != L'\n');
      logical = logical_entry_at(starts, nstarts, idx);
    }

    BOOL active = (logical == hl_logical);
    COLORREF bar = ((GetFocus() == A.text) || A.running)
        ? CLR_ACCENT : mix_color(CLR_ACCENT, CLR_PANEL, 45);
    RECT r = { item.left, y, item.right - S(5), y + S(18) };

    if (continuation) {
      /* Wrapped rows show only a continuation dot (blue for the active
         entry); the accent bar stays on the numbered first row. */
      draw_str(dc, L"\x00B7", r, A.f_mono,
          active ? CLR_ACCENT : CLR_GUTTER_DIM,
          DT_RIGHT | DT_TOP | DT_SINGLELINE);
      continue;
    }

    wchar_t num[32];
    StringCchPrintfW(num, 32, L"%d", logical);
    if (active) draw_gutter_active_bar(dc, item, y, num, bar);
    BOOL dim = starts ? (logical - 1 < nstarts ? blank[logical - 1] : FALSE)
                      : line_is_blank(first + i, idx);
    draw_str(dc, num, r, A.f_mono,
        active ? CLR_ACCENT : (dim ? CLR_GUTTER_DIM : CLR_FAINT),
        DT_RIGHT | DT_TOP | DT_SINGLELINE);
  }
  free(buf); free(starts); free(blank);
}

/* Double-buffered gutter. The offscreen bitmap is rebuilt only when the
   visible row range, active logical entry, gutter width, or focus tint changes;
   ordinary typing just blits the cached pixels, so numbers/dots never jitter. */
static void paint_gutter_buffered(LPDRAWITEMSTRUCT d) {
  RECT r = d->rcItem;
  int w = r.right - r.left, h = r.bottom - r.top;
  if (w <= 0 || h <= 0) return;
  int first = (int)SendMessageW(A.text, EM_GETFIRSTVISIBLELINE, 0, 0);
  int count = (int)SendMessageW(A.text, EM_GETLINECOUNT, 0, 0);
  if (first < 0) first = 0;
  int active = active_logical_entry();
  int bar = ((GetFocus() == A.text) || A.running) ? 1 : 0;

  BOOL need = !A.gutter_cache || A.gutter_cache_w != w ||
      A.gutter_cache_h != h || A.gutter_sig_first != first ||
      A.gutter_sig_count != count || A.gutter_sig_active != active ||
      A.gutter_sig_w != A.gutter_w || A.gutter_sig_bar != bar;
  if (need) {
    if (!A.gutter_cache || A.gutter_cache_w != w || A.gutter_cache_h != h) {
      if (A.gutter_cache) DeleteObject(A.gutter_cache);
      A.gutter_cache = CreateCompatibleBitmap(d->hDC, w, h);
      A.gutter_cache_w = w;
      A.gutter_cache_h = h;
    }
    if (A.gutter_cache) {
      HDC mem = CreateCompatibleDC(d->hDC);
      HGDIOBJ old = SelectObject(mem, A.gutter_cache);
      RECT mr = { 0, 0, w, h };
      d2_begin(mem);
      fill_rect(mem, mr, A.b_panel);
      draw_line_numbers(mem, mr);
      d2_end();
      SelectObject(mem, old);
      DeleteDC(mem);
      A.gutter_sig_first = first;
      A.gutter_sig_count = count;
      A.gutter_sig_active = active;
      A.gutter_sig_w = A.gutter_w;
      A.gutter_sig_bar = bar;
    }
  }
  d2_end();
  if (A.gutter_cache) {
    HDC mem = CreateCompatibleDC(d->hDC);
    HGDIOBJ old = SelectObject(mem, A.gutter_cache);
    BitBlt(d->hDC, r.left, r.top, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old);
    DeleteDC(mem);
  }
}

/* Double-buffered Message Pool bar. The chrome and readout are composed once
   into an offscreen bitmap and only regenerated when the formatted stats, the
   pool label/selection or the hover/pressed state actually changes; ordinary
   repaints just blit identical pixels, so the bar and stats never shake. */
static void paint_pool_buffered(LPDRAWITEMSTRUCT d, BOOL pressed) {
  RECT r = d->rcItem;
  int w = r.right - r.left, h = r.bottom - r.top;
  if (w <= 0 || h <= 0) return;
  wchar_t stats[80], label[96];
  format_pool_stats(stats, 80);
  GetWindowTextW(d->hwndItem, label, 96);
  BOOL hot = A.hover_ctl == ID_POOL;
  int sel = (pool_popup ? 1 : 0) | (hot ? 2 : 0) | (pressed ? 4 : 0);
  BOOL need = !A.pool_cache || A.pool_cache_w != w ||
      A.pool_cache_h != h || A.pool_cache_sel != sel ||
      wcscmp(A.pool_cache_stats, stats) != 0 ||
      wcscmp(A.pool_cache_label, label) != 0;
  if (need) {
    if (!A.pool_cache || A.pool_cache_w != w || A.pool_cache_h != h) {
      if (A.pool_cache) DeleteObject(A.pool_cache);
      A.pool_cache = CreateCompatibleBitmap(d->hDC, w, h);
      A.pool_cache_w = w;
      A.pool_cache_h = h;
    }
    if (A.pool_cache) {
      HDC mem = CreateCompatibleDC(d->hDC);
      HGDIOBJ old = SelectObject(mem, A.pool_cache);
      RECT mr = { 0, 0, w, h };
      d2_begin(mem);
      COLORREF fill = pressed ? mix_color(CLR_PANEL2, CLR_ACCENT, 16)
          : ((hot || pool_popup) ? mix_color(CLR_PANEL2, CLR_TEXT, 7) : CLR_EDIT);
      COLORREF accent = (pool_popup || hot) ? CLR_ACCENT : CLR_BORDER;
      aa_widget(mem, mr, radius_ctrl(), CLR_PANEL, fill, accent);
      RECT tr = { S(10), 0, w - S(22), h };
      int stats_w = text_w(mem, A.f_sub, stats);
      int stats_right = w - S(24);
      int stats_left = stats_right - stats_w;
      if (stats_left >= S(150)) {
        RECT sr = { stats_left, 0, stats_right, h };
        draw_str(mem, stats, sr, A.f_sub, CLR_FAINT,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        tr.right = stats_left - S(10);
      }
      draw_str(mem, label, tr, A.f_body, CLR_TEXT,
          DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
      int cx = w - S(12), cy = h / 2;
      POINT chev[3] = {
        { cx - S(3), cy - S(1) }, { cx, cy + S(2) }, { cx + S(3), cy - S(1) }
      };
      d2_lines(mem, chev, 3,
          (pool_popup || hot) ? CLR_ACCENT : CLR_MUTED, (float)S(1));
      d2_end();
      SelectObject(mem, old);
      DeleteDC(mem);
      A.pool_cache_sel = sel;
      StringCchCopyW(A.pool_cache_stats, 80, stats);
      StringCchCopyW(A.pool_cache_label, 96, label);
    }
  }
  d2_end();
  if (A.pool_cache) {
    HDC mem = CreateCompatibleDC(d->hDC);
    HGDIOBJ old = SelectObject(mem, A.pool_cache);
    BitBlt(d->hDC, r.left, r.top, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old);
    DeleteDC(mem);
  }
}
/* ---------- owner draw ---------- */
static void draw_item(LPDRAWITEMSTRUCT d) {
  HDC dc = d->hDC;
  BOOL pressed = (d->itemState & ODS_SELECTED) != 0;

  if (d->CtlID == ID_PROGRESS) {
    RECT r = d->rcItem;
    if (r.bottom - r.top <= 1) return;
    aa_widget(dc, r, radius_ctrl(), CLR_BG, CLR_EDIT, CLR_BORDER);
    RECT inner = { r.left + 1, r.top + 1, r.right - 1, r.bottom - 1 };
    if (inner.right <= inner.left) return;
    if (A.progress_marquee) {
      int span = (inner.right - inner.left) / 3;
      if (span < S(24)) span = S(24);
      ULONGLONG phase = (GetTickCount64() / 20) % (ULONGLONG)(inner.right - inner.left + span);
      RECT seg = inner;
      seg.left = inner.left + (int)phase - span;
      seg.right = seg.left + span;
      if (seg.left < inner.left) seg.left = inner.left;
      if (seg.right > inner.right) seg.right = inner.right;
      if (seg.right > seg.left) fill_rect(dc, seg, A.b_accent);
    } else if (A.progress_pos > 0) {
      int w = (inner.right - inner.left) * A.progress_pos / 100;
      if (w > inner.right - inner.left) w = inner.right - inner.left;
      RECT seg = { inner.left, inner.top, inner.left + w, inner.bottom };
      fill_rect(dc, seg, A.b_accent);
    }
    return;
  }

  if (d->CtlID == ID_GUTTER) {
    paint_gutter_buffered(d);
    return;
  }

  if (d->CtlID == ID_INF ||
      d->CtlID == ID_SHIFT_ENTER || d->CtlID == ID_FOCUS ||
      d->CtlID == ID_OPT_TRAY || d->CtlID == ID_OPT_AUTOSTOP || d->CtlID == ID_OPT_STARTUP) {
    fill_rect(dc, d->rcItem, pressed ? A.b_panel2 : A.b_panel);
    int box = S(14);
    RECT b = { d->rcItem.left + S(1),
               d->rcItem.top + (d->rcItem.bottom - d->rcItem.top - box) / 2, 0, 0 };
    b.right = b.left + box;
    b.bottom = b.top + box;
    BOOL on = is_checked(d->hwndItem);
    aa_widget(dc, b, S(4), pressed ? CLR_PANEL2 : CLR_PANEL,
        on ? CLR_ACCENT : CLR_EDIT, on ? CLR_ACCENT : CLR_BORDER);
    if (on) {
      POINT chk[3] = {
        { b.left + S(3), b.top + S(7) },
        { b.left + S(6), b.top + S(10) },
        { b.left + S(11), b.top + S(4) }
      };
      d2_lines(dc, chk, 3, CLR_DARK, (float)S(2));
    }
    wchar_t label[64];
    GetWindowTextW(d->hwndItem, label, 64);
    RECT tr = { b.right + S(6), d->rcItem.top, d->rcItem.right, d->rcItem.bottom };
    draw_str(dc, label, tr, A.f_body, on ? CLR_TEXT : CLR_MUTED,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    return;
  }

  if (d->CtlID == ID_CLICKS) {
    BOOL hot = A.hover_ctl == ID_CLICKS;
    /* AA surface supplies its own panel backdrop and inset stroke, so no
       separate rectangular fill can leave a corner cutoff under the curve. */
    COLORREF fill = pressed ? mix_color(CLR_ACCENT_SOFT, CLR_BG, 45)
        : (hot ? CLR_ACCENT_SOFT : CLR_PANEL2);
    COLORREF edge = g_click_on ? CLR_ACCENT
        : (hot ? mix_color(CLR_BORDER, CLR_ACCENT, 65) : CLR_BORDER);
    int cy = (d->rcItem.top + d->rcItem.bottom) / 2;
    round_panel(dc, d->rcItem, radius_ctrl(), fill, edge);

    wchar_t label[64];
    GetWindowTextW(d->hwndItem, label, 64);
    int pad_x = S(12);
    int lead = pad_x;
    if (g_click_on) {
      RECT dot = { d->rcItem.left + pad_x, cy - S(3),
                   d->rcItem.left + pad_x + S(6), cy + S(3) };
      fill_circle(dc, dot, CLR_ACCENT);
      lead = pad_x + S(10);
    }
    RECT tr = { d->rcItem.left + lead, d->rcItem.top,
                d->rcItem.right - pad_x, d->rcItem.bottom };
    draw_str(dc, label, tr, A.f_body, CLR_TEXT,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    return;
  }

  if (d->CtlID == ID_ORDER || d->CtlID == ID_TYPING) {
    BOOL open = A.order_popup &&
        ((d->CtlID == ID_ORDER && choice_kind == 1) ||
         (d->CtlID == ID_TYPING && choice_kind == 2));
    BOOL hot = A.hover_ctl == (int)d->CtlID;
    COLORREF fill = pressed ? mix_color(CLR_PANEL2, CLR_ACCENT, 18) : ((hot || open) ? mix_color(CLR_PANEL2, CLR_TEXT, 6) : CLR_PANEL2);
    COLORREF edge = (open || hot) ? CLR_ACCENT : CLR_BORDER;
    round_panel(dc, d->rcItem, radius_ctrl(), fill, edge);
    wchar_t label[64];
    GetWindowTextW(d->hwndItem, label, 64);
    RECT tr = { d->rcItem.left + S(10), d->rcItem.top,
                d->rcItem.right - S(22), d->rcItem.bottom };
    draw_str(dc, label, tr, A.f_body, CLR_TEXT,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    int cx = d->rcItem.right - S(12);
    int cy = (d->rcItem.top + d->rcItem.bottom) / 2;
    POINT chev[3] = {
      { cx - S(3), cy - S(1) }, { cx, cy + S(2) }, { cx + S(3), cy - S(1) }
    };
    d2_lines(dc, chev, 3, (open || hot) ? CLR_ACCENT : CLR_MUTED,
        (float)S(1));
    return;
  }

  if (d->CtlID == ID_UNIT || d->CtlID == ID_STOP_UNIT) {
    BOOL stop = d->CtlID == ID_STOP_UNIT;
    BOOL dim = stop && !A.autostop_on;
    BOOL hot = !dim && A.hover_ctl == (int)d->CtlID;
    BOOL open = A.unit_popup && unit_popup_kind == (stop ? 1 : 0);
    int ui = stop ? A.autostop_unit : A.unit_index;
    if (ui < 0) ui = 0;
    if (ui > 5) ui = 5;
    COLORREF fill = dim ? mix_color(CLR_PANEL2, CLR_PANEL, 50) : (pressed ? mix_color(CLR_PANEL2, CLR_ACCENT, 18) : ((hot || open) ? mix_color(CLR_PANEL2, CLR_TEXT, 6) : CLR_PANEL2));
    round_panel(dc, d->rcItem, radius_ctrl(), fill,
        dim ? mix_color(CLR_BORDER, CLR_BG, 40)
            : ((hot || open) ? CLR_ACCENT : CLR_BORDER));
    RECT tr = { d->rcItem.left + S(10), d->rcItem.top,
                d->rcItem.right - S(22), d->rcItem.bottom };
    draw_str(dc, UNIT_NAMES[ui], tr, A.f_body, dim ? CLR_FAINT : CLR_TEXT,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    int cx = d->rcItem.right - S(12);
    int cy = (d->rcItem.top + d->rcItem.bottom) / 2;
    POINT chev[3] = {
      { cx - S(3), cy - S(1) }, { cx, cy + S(2) }, { cx + S(3), cy - S(1) }
    };
    d2_lines(dc, chev, 3,
        dim ? CLR_FAINT : ((hot || open) ? CLR_ACCENT : CLR_MUTED),
        (float)S(1));
    return;
  }

  if (d->CtlID == ID_POOL) {
    paint_pool_buffered(d, pressed);
    return;
  }

  if (d->CtlID == ID_NAV_LEFT || d->CtlID == ID_NAV_UP ||
      d->CtlID == ID_NAV_DOWN || d->CtlID == ID_NAV_RIGHT) {
    BOOL hot = A.hover_ctl == (int)d->CtlID;
    BOOL pressed = (d->itemState & ODS_SELECTED) || (A.nav_dir == (int)d->CtlID - ID_NAV_LEFT && A.nav_capture);
    COLORREF fill = pressed ? mix_color(CLR_PANEL2, CLR_ACCENT, 18)
        : (hot ? mix_color(CLR_PANEL2, CLR_TEXT, 6) : CLR_PANEL2);
    COLORREF edge = (hot || pressed) ? CLR_ACCENT : CLR_BORDER;
    aa_widget(dc, d->rcItem, radius_ctrl(), CLR_BG, fill, edge);
    wchar_t label[8];
    GetWindowTextW(d->hwndItem, label, 8);
    draw_str(dc, label, d->rcItem, A.f_button, pressed ? CLR_TEXT : (hot ? CLR_TEXT : CLR_MUTED),
        DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    return;
  }

  if (d->CtlID == ID_HOT_START || d->CtlID == ID_HOT_STOP ||
      d->CtlID == ID_HOT_PAUSE || d->CtlID == ID_HOT_RESUME) {
    BOOL capturing = (A.capture == d->CtlID);
    BOOL hot = A.hover_ctl == (int)d->CtlID;
    BOOL active = d->CtlID == ID_HOT_START ? A.hot_start_ok
        : d->CtlID == ID_HOT_STOP ? A.hot_stop_ok
        : d->CtlID == ID_HOT_PAUSE ? A.hot_pause_ok : A.hot_resume_ok;
    COLORREF edge = capturing ? CLR_ACCENT : (hot ? CLR_ACCENT : CLR_BORDER);
    COLORREF fill = capturing ? CLR_ACCENT_SOFT : (pressed ? mix_color(CLR_PANEL2, CLR_ACCENT, 18) : (hot ? mix_color(CLR_PANEL2, CLR_TEXT, 6) : CLR_PANEL2));
    round_panel(dc, d->rcItem, radius_ctrl(), fill, edge);
    wchar_t hot_label[96];
    GetWindowTextW(d->hwndItem, hot_label, 96);
    RECT tr = d->rcItem;
    tr.left += S(4);
    tr.right -= S(4);
    draw_str(dc, hot_label, tr, A.f_button, capturing ? CLR_ACCENT : CLR_TEXT,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    return;
  }

  wchar_t label[96];
  GetWindowTextW(d->hwndItem, label, 96);
  BOOL capturing = (A.capture == d->CtlID);
  BOOL hot = A.hover_ctl == (int)d->CtlID;
  BOOL is_clear = (d->CtlID == ID_CLEAR);
  BOOL on_find = (d->CtlID == ID_FIND_PREV || d->CtlID == ID_FIND_NEXT || d->CtlID == ID_FIND_CLOSE);
  COLORREF fill = capturing ? CLR_ACCENT : (pressed ? mix_color(CLR_PANEL2, CLR_ACCENT, 18) : (hot ? mix_color(CLR_PANEL2, CLR_TEXT, 6) : CLR_PANEL2));
  COLORREF border = capturing ? CLR_ACCENT : (hot ? (is_clear ? mix_color(CLR_BORDER, CLR_DANGER, 35) : CLR_ACCENT) : CLR_BORDER);
  COLORREF fg = capturing ? CLR_DARK : (is_clear && hot ? mix_color(CLR_TEXT, CLR_DANGER, 25) : CLR_TEXT);
  aa_widget(dc, d->rcItem, radius_ctrl(),
      on_find ? CLR_PANEL2 : CLR_PANEL, fill, border);
  draw_str(dc, label, d->rcItem, A.f_button, fg,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

/* Track pointer hover over owner-drawn buttons/dropdowns so they share the
   same responsive highlight. The subclass id doubles as the control id. */
static LRESULT CALLBACK hover_btn_proc(HWND hwnd, UINT msg, WPARAM wp,
    LPARAM lp, UINT_PTR id, DWORD_PTR ref) {
  (void)ref;
  if (msg == WM_MOUSEMOVE) {
    if (A.hover_ctl != (int)id) {
      A.hover_ctl = (int)id;
      InvalidateRect(hwnd, NULL, TRUE);
    }
    TRACKMOUSEEVENT tme;
    ZeroMemory(&tme, sizeof(tme));
    tme.cbSize = sizeof(tme);
    tme.dwFlags = TME_LEAVE;
    tme.hwndTrack = hwnd;
    TrackMouseEvent(&tme);
  } else if (msg == WM_MOUSELEAVE) {
    if (A.hover_ctl == (int)id) {
      A.hover_ctl = 0;
      InvalidateRect(hwnd, NULL, TRUE);
    }
  } else if (msg == WM_LBUTTONDOWN) {
    if (id >= (UINT_PTR)ID_NAV_LEFT && id <= (UINT_PTR)ID_NAV_RIGHT) {
      /* Hold-to-repeat is handled by the main window capture/timer. */
      nav_start((int)id - ID_NAV_LEFT);
      return 0;
    }
  } else if (msg == WM_LBUTTONUP) {
    if (id >= (UINT_PTR)ID_NAV_LEFT && id <= (UINT_PTR)ID_NAV_RIGHT) {
      nav_stop();
    }
  } else if (msg == WM_CAPTURECHANGED) {
    if (id >= (UINT_PTR)ID_NAV_LEFT && id <= (UINT_PTR)ID_NAV_RIGHT) {
      /* nav_start() moves capture to the main window; ignore that handoff. */
      if (!(A.nav_capture && GetCapture() == A.hwnd)) nav_stop();
    }
  } else if (msg == WM_KILLFOCUS) {
    if (id >= (UINT_PTR)ID_NAV_LEFT && id <= (UINT_PTR)ID_NAV_RIGHT) {
      HWND next = (HWND)wp;
      /* Allow focus to move to the editor during an active nav hold. */
      if (!(A.nav_capture && next == A.text)) nav_stop();
    }
  } else if (msg == WM_NCDESTROY) {
    if (id >= (UINT_PTR)ID_NAV_LEFT && id <= (UINT_PTR)ID_NAV_RIGHT) nav_stop();
    RemoveWindowSubclass(hwnd, hover_btn_proc, id);
  }
  return DefSubclassProc(hwnd, msg, wp, lp);
}

/* ---------- clear confirmation ---------- */
static void confirm_layout(HWND hwnd) {
  RECT rc;
  GetClientRect(hwnd, &rc);
  int pad = S(18);
  int btn_h = S(28);
  int gap = S(10);
  HDC dc = GetDC(hwnd);
  int clear_w = text_w(dc, A.f_button, confirm_accept) + S(30);
  int cancel_w = text_w(dc, A.f_button, L"Cancel") + S(30);
  ReleaseDC(hwnd, dc);
  if (clear_w < S(74)) clear_w = S(74);
  if (cancel_w < S(82)) cancel_w = S(82);
  int by = rc.bottom - pad - btn_h;
  confirm_rc_clear.left = rc.right - pad - clear_w;
  confirm_rc_clear.top = by;
  confirm_rc_clear.right = rc.right - pad;
  confirm_rc_clear.bottom = by + btn_h;
  confirm_rc_cancel.left = confirm_rc_clear.left - gap - cancel_w;
  confirm_rc_cancel.top = by;
  confirm_rc_cancel.right = confirm_rc_clear.left - gap;
  confirm_rc_cancel.bottom = by + btn_h;
}

static void confirm_paint(HWND hwnd, HDC dc, RECT client) {
  confirm_layout(hwnd);
  aa_widget(dc, client, radius_card(), CLR_BG, CLR_PANEL, CLR_BORDER);
  int pad = S(18);
  HICON icon = LoadIconW(NULL, confirm_danger ? IDI_WARNING : IDI_INFORMATION);
  if (icon) DrawIconEx(dc, pad, pad + S(1), icon, S(20), S(20), 0, NULL, DI_NORMAL);
  RECT title = { pad + S(30), pad - S(4), client.right - pad, pad + S(22) };
  draw_str(dc, confirm_title, title, A.f_title, CLR_TEXT,
      DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);
  RECT body = { pad, pad + S(44), client.right - pad, confirm_rc_cancel.top - S(22) };
  draw_str(dc, confirm_body, body, A.f_body, CLR_MUTED,
      DT_LEFT | DT_TOP | DT_WORDBREAK);
  hline(dc, pad, confirm_rc_cancel.top - S(12),
        client.right - pad * 2, CLR_DIVIDER);

  BOOL cancel_hot = confirm_hover == 0;
  BOOL cancel_focus = confirm_focus == 0;
  aa_widget(dc, confirm_rc_cancel, radius_ctrl(), CLR_PANEL, CLR_PANEL2,
      cancel_focus ? CLR_ACCENT : (cancel_hot ? CLR_MUTED : CLR_BORDER));
  draw_str(dc, L"Cancel", confirm_rc_cancel, A.f_button, CLR_TEXT,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);

  BOOL clear_hot = confirm_hover == 1;
  BOOL clear_focus = confirm_focus == 1;
  COLORREF accept_color = confirm_danger ? CLR_DANGER : CLR_TEXT;
  aa_widget(dc, confirm_rc_clear, radius_ctrl(), CLR_PANEL,
      clear_hot && confirm_danger ? CLR_DANGER_BG : CLR_PANEL2,
      clear_focus ? CLR_ACCENT : (clear_hot ? accept_color : CLR_BORDER));
  draw_str(dc, confirm_accept, confirm_rc_clear, A.f_button, accept_color,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}

static LRESULT CALLBACK confirm_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_CREATE:
      confirm_layout(hwnd);
      return 0;
    case WM_SIZE:
      confirm_layout(hwnd);
      InvalidateRect(hwnd, NULL, FALSE);
      return 0;
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      RECT rc;
      GetClientRect(hwnd, &rc);
      d2_begin(dc);
      confirm_paint(hwnd, dc, rc);
      d2_end();
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_MOUSEMOVE: {
      POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
      int hover = -1;
      if (PtInRect(&confirm_rc_cancel, pt)) hover = 0;
      else if (PtInRect(&confirm_rc_clear, pt)) hover = 1;
      if (hover != confirm_hover) {
        confirm_hover = hover;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      TRACKMOUSEEVENT tme;
      ZeroMemory(&tme, sizeof(tme));
      tme.cbSize = sizeof(tme);
      tme.dwFlags = TME_LEAVE;
      tme.hwndTrack = hwnd;
      TrackMouseEvent(&tme);
      return 0;
    }
    case WM_MOUSELEAVE:
      if (confirm_hover != -1) {
        confirm_hover = -1;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      return 0;
    case WM_SETCURSOR:
      if (LOWORD(lp) == HTCLIENT) {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hwnd, &pt);
        SetCursor(LoadCursorW(NULL,
            (PtInRect(&confirm_rc_cancel, pt) || PtInRect(&confirm_rc_clear, pt))
                ? IDC_HAND : IDC_ARROW));
        return TRUE;
      }
      break;
    case WM_LBUTTONUP: {
      POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
      if (PtInRect(&confirm_rc_cancel, pt)) {
        confirm_result = FALSE;
        DestroyWindow(hwnd);
      } else if (PtInRect(&confirm_rc_clear, pt)) {
        confirm_result = TRUE;
        DestroyWindow(hwnd);
      }
      return 0;
    }
    case WM_KEYDOWN:
      if (wp == VK_ESCAPE) {
        confirm_result = FALSE;
        DestroyWindow(hwnd);
        return 0;
      }
      if (wp == VK_TAB || wp == VK_LEFT || wp == VK_RIGHT) {
        confirm_focus = confirm_focus ? 0 : 1;
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
      }
      if (wp == VK_RETURN || wp == VK_SPACE) {
        confirm_result = confirm_focus == 1;
        DestroyWindow(hwnd);
        return 0;
      }
      break;
    case WM_CHAR:
      return 0;
    case WM_CLOSE:
      confirm_result = FALSE;
      DestroyWindow(hwnd);
      return 0;
    case WM_DESTROY:
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

static BOOL confirm_show(HWND owner, const wchar_t *title, const wchar_t *body,
    const wchar_t *accept, BOOL danger) {
  confirm_result = FALSE;
  confirm_active = TRUE;
  modal_active = TRUE;
  confirm_hover = -1;
  confirm_focus = 0;
  confirm_danger = danger;
  StringCchCopyW(confirm_title, 96, title);
  StringCchCopyW(confirm_body, 320, body);
  StringCchCopyW(confirm_accept, 32, accept);
  RECT or;
  GetWindowRect(owner, &or);
  int w = S(390), h = S(178);
  int x = or.left + ((or.right - or.left) - w) / 2;
  int y = or.top + ((or.bottom - or.top) - h) / 2;
  HWND dlg = CreateWindowExW(0,
      CONFIRM_CLASS, L"", WS_POPUP, x, y, w, h, owner, NULL,
      GetModuleHandleW(NULL), NULL);
  if (!dlg) {
    confirm_active = FALSE;
    modal_active = FALSE;
    return FALSE;
  }
  EnableWindow(owner, FALSE);
  ShowWindow(dlg, SW_SHOW);
  SetForegroundWindow(dlg);
  SetFocus(dlg);

  MSG msg;
  while (IsWindow(dlg) && GetMessageW(&msg, NULL, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  if (IsWindow(dlg)) DestroyWindow(dlg);
  confirm_active = FALSE;
  modal_active = FALSE;
  EnableWindow(owner, TRUE);
  SetForegroundWindow(owner);
  return confirm_result;
}

static BOOL confirm_clear(HWND owner) {
  return confirm_show(owner, L"Clear Message Pool",
      L"Clear all text in this Message Pool? This cannot be undone.",
      L"Clear", TRUE);
}

/* ---------- message pools ---------- */
typedef struct { wchar_t *p; size_t len, cap; } WBuf;

static BOOL wb_reserve(WBuf *b, size_t need) {
  if (b->len + need + 1 <= b->cap) return TRUE;
  size_t cap = b->cap ? b->cap : 256;
  while (cap < b->len + need + 1) cap *= 2;
  wchar_t *p = realloc(b->p, cap * sizeof(wchar_t));
  if (!p) return FALSE;
  b->p = p;
  b->cap = cap;
  return TRUE;
}

static void wb_add(WBuf *b, const wchar_t *s, size_t n) {
  if (!wb_reserve(b, n)) return;
  memcpy(b->p + b->len, s, n * sizeof(wchar_t));
  b->len += n;
  b->p[b->len] = 0;
}

static void wb_puts(WBuf *b, const wchar_t *s) {
  wb_add(b, s, wcslen(s));
}

static void wb_num(WBuf *b, long long v) {
  wchar_t t[32];
  StringCchPrintfW(t, 32, L"%lld", v);
  wb_puts(b, t);
}

static void trim_ws(wchar_t *s) {
  wchar_t *p = s;
  while (*p && iswspace(*p)) p++;
  if (p != s) memmove(s, p, (wcslen(p) + 1) * sizeof(wchar_t));
  size_t n = wcslen(s);
  while (n > 0 && iswspace(s[n - 1])) s[--n] = 0;
}

static void sanitize_pool_name(wchar_t *s) {
  trim_ws(s);
  for (wchar_t *p = s; *p; p++) {
    if (*p == L'\r' || *p == L'\n' || *p == L'\t') *p = L' ';
  }
}

static Pool *pool_current(void) {
  if (g_pool_count <= 0 || g_pool_index < 0 || g_pool_index >= g_pool_count) return NULL;
  return &g_pools[g_pool_index];
}

static BOOL pool_ensure_cap(int need) {
  if (need <= g_pool_cap) return TRUE;
  int cap = g_pool_cap ? g_pool_cap : 8;
  while (cap < need) cap *= 2;
  Pool *p = realloc(g_pools, (size_t)cap * sizeof(Pool));
  if (!p) return FALSE;
  g_pools = p;
  g_pool_cap = cap;
  return TRUE;
}

static BOOL pool_add_raw(int id, const wchar_t *name, const wchar_t *text) {
  if (!pool_ensure_cap(g_pool_count + 1)) return FALSE;
  Pool *p = &g_pools[g_pool_count];
  ZeroMemory(p, sizeof(*p));
  p->id = id > 0 ? id : g_next_pool_id++;
  p->p_autostop_unit = 1;
  p->name = _wcsdup(name && name[0] ? name : L"Pool");
  p->text = _wcsdup(text ? text : L"");
  p->dirty = FALSE;
  if (!p->name || !p->text) {
    free(p->name);
    free(p->text);
    p->name = NULL;
    p->text = NULL;
    return FALSE;
  }
  g_pool_count++;
  return TRUE;
}

static int pool_find_name(const wchar_t *name, int exclude_id) {
  for (int i = 0; i < g_pool_count; i++) {
    if (g_pools[i].id == exclude_id) continue;
    if (g_pools[i].name && _wcsicmp(g_pools[i].name, name) == 0) return i;
  }
  return -1;
}

static void pool_default_name(wchar_t *out, size_t cch) {
  int n = 1;
  do {
    StringCchPrintfW(out, cch, L"%d", n++);
  } while (pool_find_name(out, 0) >= 0);
}

static void pool_sync_current(void) {
  if (pool_loading) return;
  Pool *p = pool_current();
  if (!p || !A.text) return;
  wchar_t *t = window_text(A.text);
  if (!t) return;
  free(p->text);
  p->text = t;
  p->dirty = FALSE;
}

/* ---------- per-pool run profiles ---------- */
static void profile_store(Pool *p) {
  if (!p) return;
  p->p_valid = TRUE;
  p->p_infinite = A.inf_opt;
  p->p_loops = A.inf_opt ? 0 : read_int(A.edit_loops, 1, 1, 999999);
  p->p_unit = A.unit_index;
  p->p_order = A.order_index;
  p->p_paste = A.paste_mode;
  p->p_jitter = A.jitter;
  p->p_shift_enter = A.shift_enter;
  p->p_focus_lock = A.focus_lock;
  p->p_autostop_on = A.autostop_on;
  p->p_autostop_mins = A.autostop_mins;
  p->p_autostop_unit = A.autostop_unit;
  p->p_autostop_msgs = A.autostop_msgs;
  p->p_click_on = g_click_on;
  p->p_click_unit = g_click_unit;
  p->p_click_when = g_click_when;
  p->p_click_count = g_click_count;
  if (g_click_count > 0)
    memcpy(p->p_clicks, g_clicks, (size_t)g_click_count * sizeof(ClickStep));
  if (A.edit_seconds)
    GetWindowTextW(A.edit_seconds, p->p_seconds, 32);
  else
    p->p_seconds[0] = 0;
}

static void profile_apply(Pool *p) {
  if (!p || !p->p_valid) return;
  A.applying_profile = TRUE;
  A.inf_opt = p->p_infinite;
  A.unit_index = clamp_i(p->p_unit, 0, 5);
  A.order_index = clamp_i(p->p_order, 0, 2);
  A.paste_mode = p->p_paste;
  A.jitter = p->p_jitter;
  A.shift_enter = p->p_shift_enter;
  A.focus_lock = p->p_focus_lock;
  A.autostop_on = p->p_autostop_on;
  A.autostop_mins = clamp_i(p->p_autostop_mins, 0, 100000);
  A.autostop_unit = clamp_i(p->p_autostop_unit, 0, 5);
  A.autostop_msgs = clamp_i(p->p_autostop_msgs, 0, 100000000);
  A.syncing_stop = TRUE;
  if (A.edit_stop_mins) {
    wchar_t buf[16];
    StringCchPrintfW(buf, 16, L"%d", A.autostop_mins);
    SetWindowTextW(A.edit_stop_mins, buf);
  }
  if (A.edit_stop_msgs) {
    wchar_t buf[16];
    StringCchPrintfW(buf, 16, L"%d", A.autostop_msgs);
    SetWindowTextW(A.edit_stop_msgs, buf);
  }
  A.syncing_stop = FALSE;
  if (A.stop_unit) SetWindowTextW(A.stop_unit, UNIT_NAMES[A.autostop_unit]);
  /* Keep all 4 numeric inputs enabled/styled identically. */
  if (A.edit_stop_mins) { EnableWindow(A.edit_stop_mins, TRUE); center_numeric_edit(A.edit_stop_mins); }
  if (A.edit_stop_msgs) { EnableWindow(A.edit_stop_msgs, TRUE); center_numeric_edit(A.edit_stop_msgs); }
  center_numeric_edit(A.edit_loops);
  center_numeric_edit(A.edit_seconds);
  if (A.edit_seconds) {
    wchar_t buf[32];
    StringCchCopyW(buf, 32, p->p_seconds[0] ? p->p_seconds : L"0");
    SetWindowTextW(A.edit_seconds, buf);
  }
  if (A.unit) SetWindowTextW(A.unit, UNIT_NAMES[A.unit_index]);
  wchar_t loops[16];
  if (A.inf_opt)
    StringCchCopyW(loops, 16, L"\x221E");
  else
    StringCchPrintfW(loops, 16, L"%d", p->p_loops > 0 ? p->p_loops : 1);
  A.syncing_loops = TRUE;
  SetWindowTextW(A.edit_loops, loops);
  A.syncing_loops = FALSE;
  EnableWindow(A.edit_loops, !A.inf_opt);
  InvalidateRect(A.chk_inf, NULL, FALSE);
  g_click_on = p->p_click_on;
  g_click_unit = p->p_click_unit ? 1 : 0;
  g_click_when = clamp_i(p->p_click_when, 0, 2);
  g_click_count = clamp_i(p->p_click_count, 0, CLICK_MAX);
  if (g_click_count > 0)
    memcpy(g_clicks, p->p_clicks, (size_t)g_click_count * sizeof(ClickStep));
  click_sel = -1;
  click_scroll = 0;
  refresh_run_options();
  A.applying_profile = FALSE;
}

static void profiles_save(void) {
  if (g_pool_count <= 0) return;
  WBuf b;
  ZeroMemory(&b, sizeof(b));
  wb_puts(&b, PROFILES_VERSION L"\n");
  for (int i = 0; i < g_pool_count; i++) {
    Pool *p = &g_pools[i];
    if (!p->p_valid) continue;
    wb_num(&b, p->id);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_loops);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_unit);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_order);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_infinite ? 1 : 0);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_paste ? 1 : 0);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_jitter ? 1 : 0);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_shift_enter ? 1 : 0);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_focus_lock ? 1 : 0);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_autostop_on ? 1 : 0);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_autostop_mins);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_autostop_msgs);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_click_on ? 1 : 0);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_click_unit);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_click_when);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_click_count);
    wb_puts(&b, L"\t");
    wb_num(&b, p->p_autostop_unit);
    wb_puts(&b, L"\t");
    wb_puts(&b, p->p_seconds[0] ? p->p_seconds : L"0");
    for (int s = 0; s < p->p_click_count && s < CLICK_MAX; s++) {
      ClickStep *c = &p->p_clicks[s];
      wb_puts(&b, L"\t");
      wb_num(&b, c->x);
      wb_puts(&b, L",");
      wb_num(&b, c->y);
      wb_puts(&b, L",");
      wb_num(&b, c->delay_ms);
      wb_puts(&b, L",");
      wb_num(&b, c->enabled ? 1 : 0);
    }
    wb_puts(&b, L"\n");
  }
  if (b.p) {
    wchar_t path[MAX_PATH], tmp[MAX_PATH];
    config_path(path, MAX_PATH, L"profiles.dat");
    StringCchPrintfW(tmp, MAX_PATH, L"%s.tmp", path);
    file_write_utf8(tmp, b.p);
    if (!MoveFileExW(tmp, path, MOVEFILE_REPLACE_EXISTING)) DeleteFileW(tmp);
  }
  free(b.p);
}

static void profiles_load(void) {
  wchar_t path[MAX_PATH];
  config_path(path, MAX_PATH, L"profiles.dat");
  wchar_t *data = file_read_utf8(path);
  if (!data) return;
  const wchar_t *p = data;
  int ver = 0;
  if (wcsncmp(p, PROFILES_VERSION, wcslen(PROFILES_VERSION)) == 0) {
    ver = 4;
    p += wcslen(PROFILES_VERSION);
  } else if (wcsncmp(p, PROFILES_VERSION3, wcslen(PROFILES_VERSION3)) == 0) {
    ver = 3;
    p += wcslen(PROFILES_VERSION3);
  } else if (wcsncmp(p, PROFILES_VERSION2, wcslen(PROFILES_VERSION2)) == 0) {
    ver = 2;
    p += wcslen(PROFILES_VERSION2);
  } else if (wcsncmp(p, PROFILES_VERSION1, wcslen(PROFILES_VERSION1)) == 0) {
    ver = 1;
    p += wcslen(PROFILES_VERSION1);
  } else {
    free(data);
    return;
  }
  while (*p == L'\r' || *p == L'\n') p++;
  while (*p) {
    wchar_t *end;
    long id = wcstol(p, &end, 10);
    if (end == p) break;
    p = end;
    if (*p == L'\t') p++;
    long vals[16];
    int nvals = ver == 4 ? 16 : (ver == 3 ? 15 : (ver == 2 ? 14 : 6));
    BOOL ok = TRUE;
    for (int i = 0; i < nvals; i++) {
      vals[i] = wcstol(p, &end, 10);
      if (end == p) { ok = FALSE; break; }
      p = end;
      if (*p == L'\t') p++;
    }
    if (!ok) break;
    wchar_t secs[32];
    int sn = 0;
    while (*p && *p != L'\t' && *p != L'\r' && *p != L'\n' && sn < 31)
      secs[sn++] = *p++;
    secs[sn] = 0;
    ClickStep steps[CLICK_MAX];
    int stepn = 0;
    if (ver >= 2) {
      if (*p == L'\t') p++;
      int want = clamp_i((int)vals[ver >= 3 ? 14 : 13], 0, CLICK_MAX);
      for (int i = 0; i < want; i++) {
        if (!*p || *p == L'\r' || *p == L'\n') break;
        ClickStep c;
        long x = wcstol(p, &end, 10);
        if (end == p) break;
        p = end;
        if (*p == L',') p++;
        long y = wcstol(p, &end, 10);
        if (end == p) break;
        p = end;
        if (*p == L',') p++;
        long d = wcstol(p, &end, 10);
        if (end == p) break;
        p = end;
        if (*p == L',') p++;
        long en = wcstol(p, &end, 10);
        if (end == p) break;
        p = end;
        c.x = (int)x;
        c.y = (int)y;
        c.delay_ms = clamp_i((int)d, 0, 1000000);
        c.enabled = en != 0;
        steps[stepn++] = c;
        if (*p == L'\t') p++;
      }
    }
    while (*p && *p != L'\n') p++;
    if (*p == L'\n') p++;
    for (int i = 0; i < g_pool_count; i++) {
      if (g_pools[i].id != (int)id) continue;
      Pool *pool = &g_pools[i];
      pool->p_valid = TRUE;
      pool->p_loops = clamp_i((int)vals[0], 1, 999999);
      pool->p_unit = clamp_i((int)vals[1], 0, 5);
      pool->p_order = clamp_i((int)vals[2], 0, 2);
      pool->p_infinite = vals[3] != 0;
      pool->p_paste = vals[4] != 0;
      pool->p_jitter = vals[5] != 0;
      if (ver >= 2) {
        pool->p_shift_enter = vals[6] != 0;
        pool->p_focus_lock = vals[7] != 0;
        pool->p_autostop_on = vals[8] != 0;
        pool->p_autostop_mins = clamp_i((int)vals[9], 0, 100000);
        pool->p_autostop_unit = ver >= 4 ? clamp_i((int)vals[15], 0, 5) : 1;
        pool->p_autostop_msgs = clamp_i((int)vals[10], 0, 100000000);
        pool->p_click_on = vals[11] != 0;
        pool->p_click_unit = clamp_i((int)vals[12], 0, 1);
        pool->p_click_when = ver >= 3 ? clamp_i((int)vals[13], 0, 2) : 0;
        pool->p_click_count = stepn;
        if (stepn > 0)
          memcpy(pool->p_clicks, steps, (size_t)stepn * sizeof(ClickStep));
      } else {
        pool->p_shift_enter = A.shift_enter;
        pool->p_focus_lock = A.focus_lock;
        pool->p_autostop_on = A.autostop_on;
        pool->p_autostop_mins = A.autostop_mins;
        pool->p_autostop_unit = A.autostop_unit;
        pool->p_autostop_msgs = A.autostop_msgs;
        pool->p_click_on = g_click_on;
        pool->p_click_unit = g_click_unit;
        pool->p_click_when = g_click_when;
        pool->p_click_count = g_click_count;
        if (g_click_count > 0)
          memcpy(pool->p_clicks, g_clicks,
              (size_t)g_click_count * sizeof(ClickStep));
      }
      StringCchCopyW(pool->p_seconds, 32, secs[0] ? secs : L"0");
      break;
    }
  }
  free(data);
}

#define DEFAULT_POOL_TEXT L"nawaf was here"

static void ensure_default_pool_text(void) {
  if (!A.text) return;
  if (GetWindowTextLengthW(A.text) == 0) {
    SetWindowTextW(A.text, DEFAULT_POOL_TEXT);
  }
}

static void pools_save(void) {
  if (pool_loading || g_pool_count <= 0) return;
  pool_sync_current();
  WBuf b;
  ZeroMemory(&b, sizeof(b));
  wb_puts(&b, L"BLURTPOOLS1\n");
  for (int i = 0; i < g_pool_count; i++) {
    Pool *p = &g_pools[i];
    const wchar_t *name = p->name ? p->name : L"Pool";
    const wchar_t *text = p->text ? p->text : L"";
    wb_num(&b, p->id);
    wb_puts(&b, L"\t");
    wb_puts(&b, name);
    wb_puts(&b, L"\t");
    wb_num(&b, (long long)wcslen(text));
    wb_puts(&b, L"\n");
    wb_puts(&b, text);
    wb_puts(&b, L"\n");
  }
  if (b.p) {
    wchar_t path[MAX_PATH], tmp[MAX_PATH];
    config_path(path, MAX_PATH, L"pools.dat");
    StringCchPrintfW(tmp, MAX_PATH, L"%s.tmp", path);
    file_write_utf8(tmp, b.p);
    if (!MoveFileExW(tmp, path, MOVEFILE_REPLACE_EXISTING))
      DeleteFileW(tmp);
  }
  free(b.p);
  pool_dirty = FALSE;
}

static void pools_load(void) {
  wchar_t path[MAX_PATH], txt[MAX_PATH];
  wchar_t *data;
  BOOL loaded = FALSE;

  g_pool_count = 0;
  g_pool_index = 0;
  g_next_pool_id = 1;
  free(g_pools);
  g_pools = NULL;
  g_pool_cap = 0;

  config_path(path, MAX_PATH, L"pools.dat");
  data = file_read_utf8(path);
  if (data) {
    const wchar_t *p = data;
    if (wcsncmp(p, L"BLURTPOOLS1", 11) == 0) {
      p += 11;
      if (*p == L'\r') p++;
      if (*p == L'\n') p++;
      while (*p) {
        while (*p == L'\r' || *p == L'\n') p++;
        if (!*p) break;
        wchar_t *end;
        long id = wcstol(p, &end, 10);
        if (end == p) break;
        p = end;
        if (*p == L'\t') p++;
        const wchar_t *ns = p;
        while (*p && *p != L'\t' && *p != L'\r' && *p != L'\n') p++;
        int nlen = (int)(p - ns);
        if (nlen > 63) nlen = 63;
        wchar_t name[64];
        memcpy(name, ns, (size_t)nlen * sizeof(wchar_t));
        name[nlen] = 0;
        sanitize_pool_name(name);
        if (!name[0]) StringCchCopyW(name, 64, L"1");
        /* Migrate legacy default name to the numeric scheme. */
        if (_wcsicmp(name, L"Main") == 0) StringCchCopyW(name, 64, L"1");
        if (*p == L'\t') p++;
        long tlen = wcstol(p, &end, 10);
        if (end == p) break;
        p = end;
        while (*p && *p != L'\n') p++;
        if (*p == L'\n') p++;
        if (tlen < 0) tlen = 0;
        size_t avail = wcslen(p);
        size_t take = (size_t)tlen < avail ? (size_t)tlen : avail;
        wchar_t *text = malloc((take + 1) * sizeof(wchar_t));
        if (!text) break;
        memcpy(text, p, take * sizeof(wchar_t));
        text[take] = 0;
        p += take;
        if (*p == L'\r') p++;
        if (*p == L'\n') p++;
        if (pool_add_raw((int)id, name, text)) loaded = TRUE;
        free(text);
      }
    }
    free(data);
  }

  if (!loaded || g_pool_count <= 0) {
    config_path(txt, MAX_PATH, L"last.txt");
    wchar_t *legacy = file_read_utf8(txt);
    pool_add_raw(1, L"1", (legacy && legacy[0]) ? legacy : DEFAULT_POOL_TEXT);
    free(legacy);
    g_pool_index = 0;
  } else {
    g_pool_index = clamp_i(g_pool_index, 0, g_pool_count - 1);
    for (int i = 0; i < g_pool_count; i++) {
      if (!g_pools[i].text || !g_pools[i].text[0]) {
        free(g_pools[i].text);
        g_pools[i].text = _wcsdup(DEFAULT_POOL_TEXT);
      }
    }
  }

  int max_id = 0;
  for (int i = 0; i < g_pool_count; i++) {
    if (g_pools[i].id > max_id) max_id = g_pools[i].id;
  }
  g_next_pool_id = max_id + 1;

  Pool *cur = pool_current();
  pool_loading = TRUE;
  if (A.text) SetWindowTextW(A.text, cur && cur->text ? cur->text : DEFAULT_POOL_TEXT);
  pool_loading = FALSE;
  ensure_default_pool_text();
  update_count();
  pool_dirty = FALSE;
  refresh_pool_label();
  if (!loaded) pools_save();
}

static void pool_touch(void) {
  if (pool_loading || g_pool_count <= 0) return;
  pool_dirty = TRUE;
}

static void refresh_pool_label(void) {
  if (!A.btn_pool) return;
  Pool *p = pool_current();
  wchar_t label[96];
  if (p && p->name && p->name[0])
    StringCchPrintfW(label, 96, L"Message Pool \x00B7 %s", p->name);
  else
    StringCchCopyW(label, 96, L"Message Pool");
  SetWindowTextW(A.btn_pool, label);
  InvalidateRect(A.btn_pool, NULL, TRUE);
}


static void pool_switch(int idx, BOOL announce) {
  if (idx < 0 || idx >= g_pool_count || idx == g_pool_index) return;
  profile_store(pool_current());
  pool_sync_current();
  if (pool_dirty) pools_save();
  profiles_save();
  g_pool_index = idx;
  Pool *p = pool_current();
  pool_loading = TRUE;
  if (A.text) SetWindowTextW(A.text, p && p->text && p->text[0] ? p->text : DEFAULT_POOL_TEXT);
  pool_loading = FALSE;
  ensure_default_pool_text();
  pool_dirty = FALSE;
  update_count();
  InvalidateRect(A.text, NULL, TRUE);
  refresh_pool_label();
  profile_apply(p);
  history_reset();
  if (announce) {
    wchar_t msg[160];
    StringCchPrintfW(msg, 160, L"Switched to Message Pool \"%s\".",
        p && p->name ? p->name : L"Pool");
    set_status(msg, TONE_OK);
  }
  SetFocus(A.text);
}

static void pool_create(const wchar_t *name, BOOL make_current) {
  if (!pool_ensure_cap(g_pool_count + 1)) return;
  Pool *p = &g_pools[g_pool_count];
  ZeroMemory(p, sizeof(*p));
  p->id = g_next_pool_id++;
  p->p_autostop_unit = 1;
  p->name = _wcsdup(name && name[0] ? name : L"1");
  p->text = _wcsdup(DEFAULT_POOL_TEXT);
  p->dirty = FALSE;
  if (!p->name || !p->text) {
    free(p->name);
    free(p->text);
    p->name = NULL;
    p->text = NULL;
    return;
  }
  g_pool_count++;
  if (make_current) pool_switch(g_pool_count - 1, FALSE);
  refresh_pool_label();
  pools_save();
  wchar_t msg[160];
  StringCchPrintfW(msg, 160, L"Created Message Pool \"%s\".",
      p->name ? p->name : L"Pool");
  set_status(msg, TONE_OK);
  if (make_current) SetFocus(A.text);
}

static void pool_rename(int idx, const wchar_t *name) {
  if (idx < 0 || idx >= g_pool_count || !name || !name[0]) return;
  wchar_t *copy = _wcsdup(name);
  if (!copy) return;
  free(g_pools[idx].name);
  g_pools[idx].name = copy;
  refresh_pool_label();
  pools_save();
  wchar_t msg[160];
  StringCchPrintfW(msg, 160, L"Message Pool name set to \"%s\".", name);
  set_status(msg, TONE_OK);
}

static void pool_delete(int idx) {
  if (idx < 0 || idx >= g_pool_count) return;
  if (g_pool_count <= 1) {
    set_status(L"Keep at least one Message Pool.", TONE_WARN);
    return;
  }
  BOOL was_current = idx == g_pool_index;
  if (!was_current) pool_sync_current();
  wchar_t oldname[64];
  StringCchCopyW(oldname, 64, g_pools[idx].name ? g_pools[idx].name : L"Pool");
  free(g_pools[idx].name);
  free(g_pools[idx].text);
  memmove(&g_pools[idx], &g_pools[idx + 1],
      (size_t)(g_pool_count - idx - 1) * sizeof(Pool));
  g_pool_count--;
  if (!was_current && idx < g_pool_index) g_pool_index--;
  if (g_pool_index >= g_pool_count) g_pool_index = g_pool_count - 1;
  if (was_current) {
    Pool *p = pool_current();
    pool_loading = TRUE;
    if (A.text) SetWindowTextW(A.text, p && p->text && p->text[0] ? p->text : DEFAULT_POOL_TEXT);
    pool_loading = FALSE;
    ensure_default_pool_text();
    update_count();
    refresh_pool_label();
    InvalidateRect(A.text, NULL, TRUE);
    profile_apply(p);
    SetFocus(A.text);
  }
  pools_save();
  wchar_t msg[160];
  StringCchPrintfW(msg, 160, L"Deleted Message Pool \"%s\".", oldname);
  set_status(msg, TONE_MUTED);
}

static void pool_duplicate(int idx) {
  if (idx < 0 || idx >= g_pool_count) return;
  pool_sync_current();
  Pool *src = &g_pools[idx];
  wchar_t name[64];
  pool_default_name(name, 64);
  int newidx = g_pool_count;
  if (!pool_add_raw(0, name, (src->text && src->text[0]) ? src->text : DEFAULT_POOL_TEXT)) {
    set_status(L"Could not duplicate the Message Pool.", TONE_ERROR);
    return;
  }
  {
    Pool *dst = &g_pools[newidx];
    dst->p_valid = src->p_valid;
    dst->p_loops = src->p_loops;
    dst->p_unit = src->p_unit;
    dst->p_order = src->p_order;
    dst->p_infinite = src->p_infinite;
    dst->p_paste = src->p_paste;
    dst->p_jitter = src->p_jitter;
    dst->p_shift_enter = src->p_shift_enter;
    dst->p_focus_lock = src->p_focus_lock;
    dst->p_autostop_on = src->p_autostop_on;
    dst->p_autostop_mins = src->p_autostop_mins;
    dst->p_autostop_unit = src->p_autostop_unit;
    dst->p_autostop_msgs = src->p_autostop_msgs;
    dst->p_click_on = src->p_click_on;
    dst->p_click_unit = src->p_click_unit;
    dst->p_click_when = src->p_click_when;
    dst->p_click_count = src->p_click_count;
    if (src->p_click_count > 0)
      memcpy(dst->p_clicks, src->p_clicks,
          (size_t)src->p_click_count * sizeof(ClickStep));
    StringCchCopyW(dst->p_seconds, 32, src->p_seconds);
  }
  pool_switch(newidx, FALSE);
  refresh_pool_label();
  pools_save();
  wchar_t msg[160];
  StringCchPrintfW(msg, 160, L"Duplicated Message Pool to \"%s\".", name);
  set_status(msg, TONE_OK);
}

/* pool name dialog */
static void pool_name_layout(HWND hwnd) {
  RECT rc;
  GetClientRect(hwnd, &rc);
  int pad = S(18);
  int btn_h = S(28);
  int gap = S(10);
  HDC dc = GetDC(hwnd);
  int ok_w = text_w(dc, A.f_button, L"OK") + S(38);
  int cancel_w = text_w(dc, A.f_button, L"Cancel") + S(30);
  ReleaseDC(hwnd, dc);
  if (ok_w < S(78)) ok_w = S(78);
  if (cancel_w < S(88)) cancel_w = S(88);
  int by = rc.bottom - pad - btn_h;
  pool_name_ok_rc.left = rc.right - pad - ok_w;
  pool_name_ok_rc.top = by;
  pool_name_ok_rc.right = rc.right - pad;
  pool_name_ok_rc.bottom = by + btn_h;
  pool_name_cancel_rc.left = pool_name_ok_rc.left - gap - cancel_w;
  pool_name_cancel_rc.top = by;
  pool_name_cancel_rc.right = pool_name_ok_rc.left - gap;
  pool_name_cancel_rc.bottom = by + btn_h;
  pool_name_edit_rc.left = pad;
  pool_name_edit_rc.top = pad + S(56);
  pool_name_edit_rc.right = rc.right - pad;
  pool_name_edit_rc.bottom = pool_name_edit_rc.top + S(30);
  if (pool_name_edit) {
    MoveWindow(pool_name_edit, pool_name_edit_rc.left + 1,
        pool_name_edit_rc.top + 1,
        pool_name_edit_rc.right - pool_name_edit_rc.left - 2,
        pool_name_edit_rc.bottom - pool_name_edit_rc.top - 2, TRUE);
  }
}

static void pool_name_accept(HWND hwnd) {
  if (!pool_name_edit) return;
  GetWindowTextW(pool_name_edit, pool_name_value, 64);
  sanitize_pool_name(pool_name_value);
  if (!pool_name_value[0]) {
    pool_name_error = TRUE;
    StringCchCopyW(pool_name_error_msg, 96, L"Enter a name for this pool.");
    InvalidateRect(hwnd, NULL, FALSE);
    return;
  }
  if (pool_find_name(pool_name_value, pool_name_exclude) >= 0) {
    pool_name_error = TRUE;
    StringCchCopyW(pool_name_error_msg, 96, L"That name is already used.");
    InvalidateRect(hwnd, NULL, FALSE);
    return;
  }
  pool_name_ok = TRUE;
  DestroyWindow(hwnd);
}

static void pool_name_paint(HWND hwnd, HDC dc, RECT client) {
  pool_name_layout(hwnd);
  aa_widget(dc, client, radius_card(), CLR_BG, CLR_PANEL, CLR_BORDER);
  int pad = S(18);
  RECT title = { pad, pad, client.right - pad, pad + S(24) };
  draw_str(dc, pool_name_title, title, A.f_title, CLR_TEXT,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  RECT label = { pad, pad + S(32), client.right - pad, pad + S(50) };
  draw_str(dc, L"Name", label, A.f_sub, CLR_MUTED,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  aa_widget(dc, pool_name_edit_rc, radius_ctrl(), CLR_PANEL, CLR_EDIT,
      pool_name_error ? CLR_DANGER : CLR_BORDER);
  RECT err = { pad, pool_name_edit_rc.bottom + S(4), client.right - pad,
               pool_name_edit_rc.bottom + S(20) };
  if (pool_name_error) {
    draw_str(dc, pool_name_error_msg, err, A.f_sub, CLR_DANGER,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  }

  BOOL cancel_hot = pool_name_hover == 1;
  aa_widget(dc, pool_name_cancel_rc, radius_ctrl(), CLR_PANEL, CLR_PANEL2,
      cancel_hot ? CLR_MUTED : CLR_BORDER);
  draw_str(dc, L"Cancel", pool_name_cancel_rc, A.f_button, CLR_TEXT,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);

  BOOL ok_hot = pool_name_hover == 2;
  aa_widget(dc, pool_name_ok_rc, radius_ctrl(), CLR_PANEL, CLR_PANEL2,
      ok_hot ? CLR_ACCENT : CLR_BORDER);
  draw_str(dc, L"OK", pool_name_ok_rc, A.f_button,
      ok_hot ? CLR_TEXT : CLR_MUTED,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

static LRESULT CALLBACK pool_edit_sub(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
    UINT_PTR id, DWORD_PTR ref) {
  (void)id; (void)ref;
  if (msg == WM_KEYDOWN) {
    if (wp == VK_RETURN) {
      PostMessageW(GetParent(hwnd), WM_APP_POOL_OK, 0, 0);
      return 0;
    }
    if (wp == VK_ESCAPE) {
      PostMessageW(GetParent(hwnd), WM_APP_POOL_CANCEL, 0, 0);
      return 0;
    }
  }
  return DefSubclassProc(hwnd, msg, wp, lp);
}

static LRESULT CALLBACK pool_name_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_CREATE: {
      pool_name_dialog = hwnd;
      pool_name_edit = CreateWindowExW(0, L"EDIT", pool_name_initial,
          WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
          0, 0, 10, 10, hwnd, (HMENU)1001, GetModuleHandleW(NULL), NULL);
      if (pool_name_edit) {
        SendMessageW(pool_name_edit, WM_SETFONT, (WPARAM)A.f_body, TRUE);
        SendMessageW(pool_name_edit, EM_SETLIMITTEXT, 63, 0);
        SetWindowTheme(pool_name_edit, L"DarkMode_Explorer", NULL);
        SetWindowSubclass(pool_name_edit, pool_edit_sub, 1, 0);
      }
      pool_name_layout(hwnd);
      return 0;
    }
    case WM_SIZE:
      pool_name_layout(hwnd);
      InvalidateRect(hwnd, NULL, FALSE);
      return 0;
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      RECT rc;
      GetClientRect(hwnd, &rc);
      d2_begin(dc);
      pool_name_paint(hwnd, dc, rc);
      d2_end();
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_CTLCOLOREDIT: {
      HDC dc = (HDC)wp;
      SetTextColor(dc, CLR_TEXT);
      SetBkColor(dc, CLR_EDIT);
      return (LRESULT)A.b_edit;
    }
    case WM_MOUSEMOVE: {
      POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
      int hover = -1;
      if (PtInRect(&pool_name_cancel_rc, pt)) hover = 1;
      else if (PtInRect(&pool_name_ok_rc, pt)) hover = 2;
      if (hover != pool_name_hover) {
        pool_name_hover = hover;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      TRACKMOUSEEVENT tme;
      ZeroMemory(&tme, sizeof(tme));
      tme.cbSize = sizeof(tme);
      tme.dwFlags = TME_LEAVE;
      tme.hwndTrack = hwnd;
      TrackMouseEvent(&tme);
      return 0;
    }
    case WM_MOUSELEAVE:
      if (pool_name_hover != -1) {
        pool_name_hover = -1;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      return 0;
    case WM_SETCURSOR:
      if (LOWORD(lp) == HTCLIENT) {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hwnd, &pt);
        SetCursor(LoadCursorW(NULL,
            (PtInRect(&pool_name_cancel_rc, pt) || PtInRect(&pool_name_ok_rc, pt))
                ? IDC_HAND : IDC_ARROW));
        return TRUE;
      }
      break;
    case WM_LBUTTONUP: {
      POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
      if (PtInRect(&pool_name_cancel_rc, pt)) {
        pool_name_ok = FALSE;
        DestroyWindow(hwnd);
      } else if (PtInRect(&pool_name_ok_rc, pt)) {
        pool_name_accept(hwnd);
      }
      return 0;
    }
    case WM_APP_POOL_OK:
      pool_name_accept(hwnd);
      return 0;
    case WM_APP_POOL_CANCEL:
      pool_name_ok = FALSE;
      DestroyWindow(hwnd);
      return 0;
    case WM_CLOSE:
      pool_name_ok = FALSE;
      DestroyWindow(hwnd);
      return 0;
    case WM_DESTROY:
      if (pool_name_dialog == hwnd) pool_name_dialog = NULL;
      pool_name_edit = NULL;
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

static BOOL pool_name_show(HWND owner, const wchar_t *title,
    const wchar_t *initial, int exclude_id) {
  pool_name_ok = FALSE;
  pool_name_error = FALSE;
  pool_name_hover = -1;
  pool_name_exclude = exclude_id;
  StringCchCopyW(pool_name_title, 64, title);
  StringCchCopyW(pool_name_initial, 64, initial ? initial : L"");
  pool_name_value[0] = 0;
  RECT or;
  GetWindowRect(owner, &or);
  int w = S(390), h = S(196);
  int x = or.left + ((or.right - or.left) - w) / 2;
  int y = or.top + ((or.bottom - or.top) - h) / 2;
  HWND dlg = CreateWindowExW(WS_EX_TOOLWINDOW, POOL_NAME_CLASS, L"",
      WS_POPUP, x, y, w, h, owner, NULL, GetModuleHandleW(NULL), NULL);
  if (!dlg) return FALSE;
  pool_name_dialog = dlg;
  EnableWindow(owner, FALSE);
  ShowWindow(dlg, SW_SHOW);
  SetForegroundWindow(dlg);
  if (pool_name_edit) {
    SetFocus(pool_name_edit);
    SendMessageW(pool_name_edit, EM_SETSEL, 0, -1);
  }
  modal_active = TRUE;
  MSG msg;
  while (IsWindow(dlg) && GetMessageW(&msg, NULL, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  if (IsWindow(dlg)) DestroyWindow(dlg);
  pool_name_dialog = NULL;
  modal_active = FALSE;
  EnableWindow(owner, TRUE);
  SetForegroundWindow(owner);
  return pool_name_ok;
}

/* pool dropdown */
static void pool_popup_metrics(void) {
  pool_row_h = S(30);
  int pad = S(6);
  int footer_h = S(34);
  int max_rows = (S(360) - footer_h - 2 * pad) / pool_row_h;
  if (max_rows < 3) max_rows = 3;
  pool_visible_rows = g_pool_count < max_rows ? g_pool_count : max_rows;
  if (pool_visible_rows < 1) pool_visible_rows = 1;
  pool_footer_y = 1 + pad + pool_visible_rows * pool_row_h;
}

static void pool_row_icon_rects(RECT row, RECT *ren, RECT *dup, RECT *del) {
  int bw = S(24);
  int extra = g_pool_count > pool_visible_rows ? S(6) : 0;
  del->right = row.right - S(5) - extra;
  del->left = del->right - bw;
  del->top = row.top + (row.bottom - row.top - bw) / 2;
  del->bottom = del->top + bw;
  dup->right = del->left - S(2);
  dup->left = dup->right - bw;
  dup->top = del->top;
  dup->bottom = del->bottom;
  /* Rename disabled. */
  ren->right = dup->left;
  ren->left = ren->right;
  ren->top = del->top;
  ren->bottom = del->bottom;
}

static void pool_popup_paint(HWND hwnd, HDC dc, RECT rc) {
  aa_widget(dc, rc, radius_card(), CLR_BG, CLR_PANEL, CLR_BORDER);
  int pad = S(6);
  int scroll = g_pool_count > pool_visible_rows;
  for (int i = pool_scroll;
       i < pool_scroll + pool_visible_rows && i < g_pool_count; i++) {
    RECT row = { 1, 1 + pad + (i - pool_scroll) * pool_row_h,
                 rc.right - 1, 1 + pad + (i - pool_scroll + 1) * pool_row_h };
    BOOL hover = pool_hover == i;
    if (hover) fill_rect(dc, row, A.b_panel2);
    if (i == g_pool_index) {
      RECT bar = { row.left, row.top + S(4), row.left + S(3), row.bottom - S(4) };
      fill_rect(dc, bar, A.b_accent);
    }
    RECT dot = { row.left + S(11), row.top + (pool_row_h - S(7)) / 2,
                 row.left + S(18), row.top + (pool_row_h - S(7)) / 2 + S(7) };
    fill_circle(dc, dot, i == g_pool_index ? CLR_ACCENT : CLR_BORDER);

    RECT ren, dup, del;
    pool_row_icon_rects(row, &ren, &dup, &del);
    int text_right = dup.left - S(4);
    RECT tr = { row.left + S(26), row.top, text_right, row.bottom };
    draw_str(dc, g_pools[i].name ? g_pools[i].name : L"1", tr, A.f_body,
        i == g_pool_index ? CLR_TEXT : CLR_MUTED,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    BOOL dup_hot = hover && pool_action == 5;
    BOOL del_hot = hover && pool_action == 3;
    if (dup_hot) fill_rect(dc, dup, A.b_accent_soft);
    if (del_hot) fill_rect(dc, del, A.b_danger_bg);
    COLORREF dup_ink = dup_hot ? CLR_ACCENT : CLR_FAINT;
    int mx = (dup.left + dup.right) / 2;
    int my = (dup.top + dup.bottom) / 2;
    RECT d1 = { mx - S(4), my - S(2), mx + S(2), my + S(4) };
    RECT d2 = { mx - S(1), my - S(4), mx + S(5), my + S(2) };
    d2_round_outline(dc, d1, S(2), dup_ink, (float)S(1));
    d2_round_outline(dc, d2, S(2), dup_ink, (float)S(1));

    COLORREF del_ink = del_hot ? CLR_DANGER : CLR_FAINT;
    mx = (del.left + del.right) / 2;
    my = (del.top + del.bottom) / 2;
    d2_line(dc, mx - S(3), my - S(3), mx + S(3), my + S(3),
        del_ink, (float)S(1));
    d2_line(dc, mx + S(3), my - S(3), mx - S(3), my + S(3),
        del_ink, (float)S(1));

    if (i + 1 < pool_scroll + pool_visible_rows && i + 1 < g_pool_count)
      hline(dc, row.left + S(10), row.bottom,
          row.right - row.left - S(20), CLR_DIVIDER);
  }

  RECT foot = { 1, pool_footer_y, rc.right - 1, pool_footer_y + S(34) };
  if (pool_hover == g_pool_count) fill_rect(dc, foot, A.b_accent_soft);
  if (g_pool_count > 0) hline(dc, 1, pool_footer_y, rc.right - 2, CLR_BORDER);
  RECT ftr = { foot.left + S(26), foot.top, foot.right - S(10), foot.bottom };
  draw_str(dc, L"+ New Message Pool", ftr, A.f_body, CLR_ACCENT,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);

  if (scroll) {
    int top = 1 + pad;
    int bottom = pool_footer_y;
    int track_h = bottom - top;
    int thumb_h = track_h * pool_visible_rows / g_pool_count;
    if (thumb_h < S(18)) thumb_h = S(18);
    int max_scroll = g_pool_count - pool_visible_rows;
    int pos = max_scroll > 0 ? pool_scroll * (track_h - thumb_h) / max_scroll : 0;
    RECT track = { rc.right - S(5), top, rc.right - S(2), bottom };
    fill_rect(dc, track, A.b_bg);
    RECT thumb = { track.left, top + pos, track.right, top + pos + thumb_h };
    HBRUSH thumb_brush = CreateSolidBrush(CLR_FAINT);
    fill_rect(dc, thumb, thumb_brush);
    DeleteObject(thumb_brush);
  }
}

static int pool_popup_hit(HWND hwnd, int x, int y, int *action) {
  RECT rc;
  GetClientRect(hwnd, &rc);
  int pad = S(6);
  *action = 0;
  if (y >= pool_footer_y && y < rc.bottom - 1) {
    *action = 4;
    return g_pool_count;
  }
  if (y < 1 + pad) return -1;
  int idx = pool_scroll + (y - 1 - pad) / pool_row_h;
  if (idx < 0 || idx >= g_pool_count) return -1;
  RECT row = { 1, 1 + pad + (idx - pool_scroll) * pool_row_h,
               rc.right - 1, 1 + pad + (idx - pool_scroll + 1) * pool_row_h };
  RECT ren, dup, del;
  pool_row_icon_rects(row, &ren, &dup, &del);
  POINT pt = { x, y };
  if (PtInRect(&dup, pt)) *action = 5;
  else if (PtInRect(&del, pt)) *action = 3;
  else *action = 1;
  return idx;
}

static void pool_popup_ensure_visible(int idx) {
  if (idx < 0 || idx >= g_pool_count) return;
  if (idx < pool_scroll) pool_scroll = idx;
  else if (idx >= pool_scroll + pool_visible_rows)
    pool_scroll = idx - pool_visible_rows + 1;
  int max_scroll = g_pool_count - pool_visible_rows;
  if (max_scroll < 0) max_scroll = 0;
  if (pool_scroll < 0) pool_scroll = 0;
  if (pool_scroll > max_scroll) pool_scroll = max_scroll;
}

static void pool_popup_start_new(void) {
  close_pool_popup();
  wchar_t def[64];
  pool_default_name(def, 64);
  pool_create(def, TRUE);
  SetFocus(A.text);
}

static void pool_popup_start_rename(int idx) {
  (void)idx;
  /* Renaming disabled: configs are auto-numbered. */
}

static void pool_popup_start_duplicate(int idx) {
  if (idx < 0 || idx >= g_pool_count) return;
  close_pool_popup();
  pool_duplicate(idx);
  SetFocus(A.text);
}

static void pool_popup_start_delete(int idx) {
  if (idx < 0 || idx >= g_pool_count) return;
  if (g_pool_count <= 1) {
    close_pool_popup();
    set_status(L"Keep at least one Message Pool.", TONE_WARN);
    SetFocus(A.text);
    return;
  }
  wchar_t name[64], body[320];
  StringCchCopyW(name, 64, g_pools[idx].name ? g_pools[idx].name : L"Pool");
  StringCchPrintfW(body, 320,
      L"Delete \"%s\" and all of its text? This cannot be undone.", name);
  close_pool_popup();
  if (confirm_show(A.hwnd, L"Delete Message Pool", body, L"Delete", TRUE))
    pool_delete(idx);
  SetFocus(A.text);
}

static void pool_popup_activate(int idx, int action) {
  if (idx == g_pool_count && action == 4) {
    pool_popup_start_new();
    return;
  }
  if (idx < 0 || idx >= g_pool_count) return;
  if (action == 3) pool_popup_start_delete(idx);
  else if (action == 5) pool_popup_start_duplicate(idx);
  else {
    close_pool_popup();
    pool_switch(idx, TRUE);
  }
}

static LRESULT CALLBACK pool_popup_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      RECT rc;
      GetClientRect(hwnd, &rc);
      d2_begin(dc);
      pool_popup_paint(hwnd, dc, rc);
      d2_end();
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_ERASEBKGND:
      return 1;
    case WM_MOUSEMOVE: {
      int action = 0;
      int row = pool_popup_hit(hwnd, GET_X_LPARAM(lp), GET_Y_LPARAM(lp), &action);
      if (row != pool_hover || action != pool_action) {
        pool_hover = row;
        pool_action = action;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      TRACKMOUSEEVENT tme;
      ZeroMemory(&tme, sizeof(tme));
      tme.cbSize = sizeof(tme);
      tme.dwFlags = TME_LEAVE;
      tme.hwndTrack = hwnd;
      TrackMouseEvent(&tme);
      return 0;
    }
    case WM_MOUSELEAVE:
      if (pool_hover != -1 || pool_action != 0) {
        pool_hover = -1;
        pool_action = 0;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      return 0;
    case WM_SETCURSOR:
      if (LOWORD(lp) == HTCLIENT) {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hwnd, &pt);
        int action = 0;
        pool_popup_hit(hwnd, pt.x, pt.y, &action);
        SetCursor(LoadCursorW(NULL, action ? IDC_HAND : IDC_ARROW));
        return TRUE;
      }
      break;
    case WM_LBUTTONUP: {
      int action = 0;
      int row = pool_popup_hit(hwnd, GET_X_LPARAM(lp), GET_Y_LPARAM(lp), &action);
      if (row >= 0 && action) pool_popup_activate(row, action);
      return 0;
    }
    case WM_MOUSEWHEEL: {
      int delta = GET_WHEEL_DELTA_WPARAM(wp);
      int max_scroll = g_pool_count - pool_visible_rows;
      if (max_scroll < 0) max_scroll = 0;
      pool_scroll -= delta / WHEEL_DELTA;
      if (pool_scroll < 0) pool_scroll = 0;
      if (pool_scroll > max_scroll) pool_scroll = max_scroll;
      InvalidateRect(hwnd, NULL, FALSE);
      return 0;
    }
    case WM_KEYDOWN: {
      int row = pool_hover;
      if (wp == VK_DOWN) {
        if (row < 0) row = g_pool_index;
        else if (row < g_pool_count) row++;
        if (row > g_pool_count) row = g_pool_count;
        pool_hover = row;
        pool_action = row == g_pool_count ? 4 : 1;
        if (row < g_pool_count) pool_popup_ensure_visible(row);
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
      }
      if (wp == VK_UP) {
        if (row < 0) row = g_pool_index;
        else if (row > 0) row--;
        pool_hover = row;
        pool_action = row == g_pool_count ? 4 : 1;
        if (row < g_pool_count) pool_popup_ensure_visible(row);
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
      }
      if (wp == VK_ESCAPE) {
        close_pool_popup();
        SetFocus(A.text);
        return 0;
      }
      if (wp == VK_RETURN || wp == VK_SPACE) {
        int act = pool_action;
        if (row < 0) { row = g_pool_index; act = 1; }
        if (row >= 0 && (act || row == g_pool_count))
          pool_popup_activate(row, row == g_pool_count ? 4 : (act == 2 || act == 3 || act == 5 ? act : 1));
        return 0;
      }
      if (wp == VK_F2) {
        return 0;
      }
      if ((GetKeyState(VK_CONTROL) & 0x8000) && (wp == 'D' || wp == 'd')) {
        if (row >= 0 && row < g_pool_count) pool_popup_start_duplicate(row);
        return 0;
      }
      if (wp == VK_DELETE) {
        if (row >= 0 && row < g_pool_count) pool_popup_start_delete(row);
        return 0;
      }
      if ((GetKeyState(VK_CONTROL) & 0x8000) && (wp == 'N' || wp == 'n')) {
        pool_popup_start_new();
        return 0;
      }
      return 0;
    }
    case WM_ACTIVATE:
      if (pool_popup_ready && LOWORD(wp) == WA_INACTIVE) close_pool_popup();
      return 0;
    case WM_KILLFOCUS:
      if (pool_popup_ready) close_pool_popup();
      return 0;
    case WM_DESTROY:
      if (pool_popup == hwnd) pool_popup = NULL;
      pool_popup_ready = FALSE;
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

static void close_pool_popup(void) {
  HWND h = pool_popup;
  if (!h) return;
  pool_popup = NULL;
  pool_popup_ready = FALSE;
  if (A.btn_pool) InvalidateRect(A.btn_pool, NULL, FALSE);
  DestroyWindow(h);
}

static void open_pool_popup(void) {
  if (pool_popup) { close_pool_popup(); return; }
  if (g_pool_count <= 0) return;
  close_choice_popup();
  RECT b, wa;
  GetWindowRect(A.btn_pool, &b);
  work_area(&wa);
  pool_popup_metrics();
  int pad = S(6);
  int w = b.right - b.left;
  if (w < S(280)) w = S(280);
  int wa_w = wa.right - wa.left;
  if (w > wa_w - S(8)) w = wa_w - S(8);
  int h = pool_footer_y + S(34) + pad + 1;
  int x = b.left;
  if (x + w > wa.right - S(4)) x = wa.right - S(4) - w;
  if (x < wa.left + S(4)) x = wa.left + S(4);
  int y = b.bottom + S(2);
  if (y + h > wa.bottom - S(4)) y = b.top - h - S(2);
  if (y < wa.top + S(4)) y = wa.top + S(4);
  pool_hover = -1;
  pool_action = 0;
  pool_scroll = 0;
  if (g_pool_index >= pool_visible_rows)
    pool_scroll = g_pool_index - pool_visible_rows + 1;
  pool_popup = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
      POOL_POPUP_CLASS, L"", WS_POPUP, x, y, w, h, A.hwnd, NULL,
      GetModuleHandleW(NULL), NULL);
  if (!pool_popup) return;
  pool_popup_ready = FALSE;
  if (A.btn_pool) InvalidateRect(A.btn_pool, NULL, FALSE);
  ShowWindow(pool_popup, SW_SHOW);
  SetFocus(pool_popup);
  pool_popup_ready = TRUE;
  InvalidateRect(pool_popup, NULL, TRUE);
}

/* ---------- settings ---------- */
static void hot_fields(int which, UINT **mods, UINT **vk, BOOL **ok,
    wchar_t **label, HWND *btn) {
  switch (which) {
    case 1:
      *mods = &A.hot_start_mods; *vk = &A.hot_start_vk;
      *ok = &A.hot_start_ok; *label = A.hot_start_label;
      *btn = A.btn_hot_start; break;
    case 2:
      *mods = &A.hot_stop_mods; *vk = &A.hot_stop_vk;
      *ok = &A.hot_stop_ok; *label = A.hot_stop_label;
      *btn = A.btn_hot_stop; break;
    case 3:
      *mods = &A.hot_pause_mods; *vk = &A.hot_pause_vk;
      *ok = &A.hot_pause_ok; *label = A.hot_pause_label;
      *btn = A.btn_hot_pause; break;
    default:
      *mods = &A.hot_resume_mods; *vk = &A.hot_resume_vk;
      *ok = &A.hot_resume_ok; *label = A.hot_resume_label;
      *btn = A.btn_hot_resume; break;
  }
}

static void apply_hotkey(int which, UINT mods, UINT vk) {
  UINT *set_mods, *set_vk;
  BOOL *ok;
  wchar_t *label;
  HWND btn;
  if (which < 1 || which > 4) return;
  hot_fields(which, &set_mods, &set_vk, &ok, &label, &btn);
  UnregisterHotKey(A.hwnd, which);
  *ok = vk && RegisterHotKey(A.hwnd, which, mods | MOD_NOREPEAT, vk);
  if (*ok) {
    *set_mods = mods;
    *set_vk = vk;
    key_name(mods, vk, label, 64);
    g_hot_err[which - 1] = 0;
  } else {
    StringCchCopyW(label, 64, L"Unavailable");
    g_hot_err[which - 1] = GetLastError();
    if (!g_hot_err[which - 1]) g_hot_err[which - 1] = ERROR_HOTKEY_ALREADY_REGISTERED;
  }
  refresh_hotkey_labels();
  if (btn) InvalidateRect(btn, NULL, TRUE);
  InvalidateRect(A.hwnd, &A.rc_header, FALSE);
}

/* Surface a startup hotkey failure. A key can be
   taken by another program before Blurt starts, which would otherwise leave
   a silently dead shortcut. */
static void hotkey_report(void) {
  static const wchar_t *names[4] = { L"Start", L"Stop", L"Pause", L"Resume" };
  int first = -1;
  for (int i = 0; i < 4; i++) {
    if (g_hot_err[i]) { first = i; break; }
  }
  if (first < 0) return;
  wchar_t msg[192];
  StringCchPrintfW(msg, 192,
      L"Hotkey warning: %s is already registered by another app. Click its key to choose another.",
      names[first]);
  set_status(msg, TONE_WARN);
}

static void click_settings_load(const wchar_t *ini) {
  g_click_on = GetPrivateProfileIntW(L"clicks", L"on", 0, ini) != 0;
  g_click_unit = GetPrivateProfileIntW(L"clicks", L"unit", 0, ini) != 0;
  g_click_when = clamp_i((int)GetPrivateProfileIntW(L"clicks", L"when", 0, ini),
      0, 2);
  int cc = (int)GetPrivateProfileIntW(L"clicks", L"count", 0, ini);
  if (cc < 0) cc = 0;
  if (cc > CLICK_MAX) cc = CLICK_MAX;
  g_click_count = 0;
  for (int i = 0; i < cc; i++) {
    wchar_t key[16], val[96];
    int x = 0, y = 0, d = 0, en = 1;
    StringCchPrintfW(key, 16, L"s%d", i);
    GetPrivateProfileStringW(L"clicks", key, L"", val, 96, ini);
    if (swscanf_s(val, L"%d,%d,%d,%d", &x, &y, &d, &en) == 4) {
      ClickStep *s = &g_clicks[g_click_count++];
      s->x = x;
      s->y = y;
      s->delay_ms = d < 0 ? 0 : d;
      s->enabled = en != 0;
    }
  }
  if (g_click_count == 0) g_click_on = FALSE;
}

static void click_settings_save(const wchar_t *ini) {
  wchar_t buf[128];
  WritePrivateProfileStringW(L"clicks", L"on", g_click_on ? L"1" : L"0", ini);
  WritePrivateProfileStringW(L"clicks", L"unit", g_click_unit ? L"1" : L"0", ini);
  StringCchPrintfW(buf, 128, L"%d", g_click_when);
  WritePrivateProfileStringW(L"clicks", L"when", buf, ini);
  StringCchPrintfW(buf, 128, L"%d", g_click_count);
  WritePrivateProfileStringW(L"clicks", L"count", buf, ini);
  for (int i = 0; i < g_click_count; i++) {
    wchar_t key[16], val[96];
    StringCchPrintfW(key, 16, L"s%d", i);
    StringCchPrintfW(val, 96, L"%d,%d,%d,%d", g_clicks[i].x, g_clicks[i].y,
        g_clicks[i].delay_ms, g_clicks[i].enabled ? 1 : 0);
    WritePrivateProfileStringW(L"clicks", key, val, ini);
  }
}

static void load_settings(void) {
  wchar_t ini[MAX_PATH], buf[128];
  int loops, infinite, unit;

  config_path(ini, MAX_PATH, L"settings.ini");

  loops = (int)GetPrivateProfileIntW(L"ui", L"loops", 1, ini);
  if (loops < 0) loops = 0;
  infinite = (int)GetPrivateProfileIntW(L"ui", L"infinite", loops == 0 ? 1 : 0, ini);
  if (infinite || loops == 0) {
    loops = 0;
    infinite = 1;
  } else {
    infinite = 0;
  }
  A.inf_opt = infinite != 0;
  set_infinite(A.inf_opt, TRUE);
  sync_loops_status();

  GetPrivateProfileStringW(L"ui", L"seconds", L"0", buf, 128, ini);
  SetWindowTextW(A.edit_seconds, buf);
  unit = (int)GetPrivateProfileIntW(L"ui", L"unit", 0, ini);
  A.unit_index = clamp_i(unit, 0, 5);
  SetWindowTextW(A.unit, UNIT_NAMES[A.unit_index]);

  A.order_index = clamp_i((int)GetPrivateProfileIntW(L"ui", L"order", 0, ini), 0, 2);
  A.paste_mode = GetPrivateProfileIntW(L"ui", L"paste", 0, ini) != 0;
  A.jitter = GetPrivateProfileIntW(L"ui", L"jitter", 0, ini) != 0;
  A.shift_enter = GetPrivateProfileIntW(L"ui", L"shift_enter", 0, ini) != 0;
  A.focus_lock = GetPrivateProfileIntW(L"ui", L"focus_lock", 0, ini) != 0;
  click_settings_load(ini);
  A.tray = GetPrivateProfileIntW(L"ui", L"tray", 0, ini) != 0;
  A.cue_sound = TRUE;
  A.cue_flash = TRUE;
  A.autostop_on = GetPrivateProfileIntW(L"ui", L"autostop_on", 0, ini) != 0;
  A.autostop_mins = clamp_i((int)GetPrivateProfileIntW(L"ui", L"autostop_mins", 0, ini), 0, 100000);
  A.autostop_unit = clamp_i((int)GetPrivateProfileIntW(L"ui", L"autostop_unit", 1, ini), 0, 5);
  A.autostop_msgs = clamp_i((int)GetPrivateProfileIntW(L"ui", L"autostop_msgs", 0, ini), 0, 100000000);
  A.syncing_stop = TRUE;
  StringCchPrintfW(buf, 128, L"%d", A.autostop_mins);
  SetWindowTextW(A.edit_stop_mins, buf);
  StringCchPrintfW(buf, 128, L"%d", A.autostop_msgs);
  SetWindowTextW(A.edit_stop_msgs, buf);
  SetWindowTextW(A.stop_unit, UNIT_NAMES[A.autostop_unit]);
  A.syncing_stop = FALSE;
  A.autostart = autostart_sync();
  if (A.chk_startup) CheckDlgButton(A.hwnd, ID_OPT_STARTUP, A.autostart ? BST_CHECKED : BST_UNCHECKED);
  refresh_run_options();

  const wchar_t *mod_keys[4] = {
    L"hot_start_mods", L"hot_stop_mods", L"hot_pause_mods", L"hot_resume_mods"
  };
  const wchar_t *vk_keys[4] = {
    L"hot_start_vk", L"hot_stop_vk", L"hot_pause_vk", L"hot_resume_vk"
  };
  const UINT def_vk[4] = { VK_F8, VK_F9, VK_F10, VK_F11 };
  UINT mods[4], vk[4];
  for (int i = 0; i < 4; i++) {
    mods[i] = (UINT)GetPrivateProfileIntW(L"ui", mod_keys[i], 0, ini);
    vk[i] = (UINT)GetPrivateProfileIntW(L"ui", vk_keys[i], def_vk[i], ini);
  }
  for (int i = 0; i < 4; i++) {
    for (int attempt = 0; attempt < 2; attempt++) {
      BOOL dup = FALSE;
      for (int j = 0; j < i; j++)
        if (mods[j] == mods[i] && vk[j] == vk[i]) dup = TRUE;
      if (!dup) break;
      mods[i] = 0;
      vk[i] = def_vk[i];
    }
  }
  for (int i = 0; i < 4; i++) apply_hotkey(i + 1, mods[i], vk[i]);
  hotkey_report();

  pools_load();
  profiles_load();
  profile_apply(pool_current());
  history_reset();
  tray_sync();

  int x = (int)GetPrivateProfileIntW(L"ui", L"x", -99999, ini);
  int y = (int)GetPrivateProfileIntW(L"ui", L"y", -99999, ini);
  int w = (int)GetPrivateProfileIntW(L"ui", L"w", 0, ini);
  int h = (int)GetPrivateProfileIntW(L"ui", L"h", 0, ini);
  if (w >= S(460) && h >= S(440)) {
    if (w < S(720)) w = S(720);
    if (h < S(520)) h = S(520);
    RECT r = { x, y, x + w, y + h };
    if (MonitorFromRect(&r, MONITOR_DEFAULTTONULL)) {
      SetWindowPos(A.hwnd, NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
      clamp_window_to_work_area(A.hwnd);
      return;
    }
  }
  center_window(A.hwnd);
}

static void save_settings(void) {
  wchar_t ini[MAX_PATH], buf[128];
  config_path(ini, MAX_PATH, L"settings.ini");

  GetWindowTextW(A.edit_loops, buf, 128);
  if (A.inf_opt || !buf[0]) StringCchCopyW(buf, 128, A.inf_opt ? L"0" : L"1");
  WritePrivateProfileStringW(L"ui", L"loops", buf, ini);
  GetWindowTextW(A.edit_seconds, buf, 128);
  WritePrivateProfileStringW(L"ui", L"seconds", buf, ini);
  StringCchPrintfW(buf, 128, L"%d", A.unit_index);
  WritePrivateProfileStringW(L"ui", L"unit", buf, ini);
  WritePrivateProfileStringW(L"ui", L"infinite", A.inf_opt ? L"1" : L"0", ini);
  StringCchPrintfW(buf, 128, L"%d", A.order_index);
  WritePrivateProfileStringW(L"ui", L"order", buf, ini);
  WritePrivateProfileStringW(L"ui", L"paste", A.paste_mode ? L"1" : L"0", ini);
  WritePrivateProfileStringW(L"ui", L"jitter", A.jitter ? L"1" : L"0", ini);
  WritePrivateProfileStringW(L"ui", L"shift_enter", A.shift_enter ? L"1" : L"0", ini);
  WritePrivateProfileStringW(L"ui", L"focus_lock", A.focus_lock ? L"1" : L"0", ini);
  WritePrivateProfileStringW(L"ui", L"tray", A.tray ? L"1" : L"0", ini);
  WritePrivateProfileStringW(L"ui", L"cue_sound", L"1", ini);
  WritePrivateProfileStringW(L"ui", L"cue_flash", L"1", ini);
  WritePrivateProfileStringW(L"ui", L"autostop_on", A.autostop_on ? L"1" : L"0", ini);
  StringCchPrintfW(buf, 128, L"%d", A.autostop_mins);
  WritePrivateProfileStringW(L"ui", L"autostop_mins", buf, ini);
  StringCchPrintfW(buf, 128, L"%d", A.autostop_unit);
  WritePrivateProfileStringW(L"ui", L"autostop_unit", buf, ini);
  StringCchPrintfW(buf, 128, L"%d", A.autostop_msgs);
  WritePrivateProfileStringW(L"ui", L"autostop_msgs", buf, ini);
  click_settings_save(ini);

  const wchar_t *mod_keys[4] = {
    L"hot_start_mods", L"hot_stop_mods", L"hot_pause_mods", L"hot_resume_mods"
  };
  const wchar_t *vk_keys[4] = {
    L"hot_start_vk", L"hot_stop_vk", L"hot_pause_vk", L"hot_resume_vk"
  };
  UINT mods[4] = { A.hot_start_mods, A.hot_stop_mods,
                   A.hot_pause_mods, A.hot_resume_mods };
  UINT vks[4] = { A.hot_start_vk, A.hot_stop_vk,
                  A.hot_pause_vk, A.hot_resume_vk };
  for (int i = 0; i < 4; i++) {
    StringCchPrintfW(buf, 128, L"%u", mods[i]);
    WritePrivateProfileStringW(L"ui", mod_keys[i], buf, ini);
    StringCchPrintfW(buf, 128, L"%u", vks[i]);
    WritePrivateProfileStringW(L"ui", vk_keys[i], buf, ini);
  }

  WINDOWPLACEMENT wp;
  ZeroMemory(&wp, sizeof(wp));
  wp.length = sizeof(wp);
  GetWindowPlacement(A.hwnd, &wp);
  RECT r = wp.rcNormalPosition;
  int vals[4] = { r.left, r.top, r.right - r.left, r.bottom - r.top };
  const wchar_t *keys[4] = { L"x", L"y", L"w", L"h" };
  for (int i = 0; i < 4; i++) {
    StringCchPrintfW(buf, 128, L"%d", vals[i]);
    WritePrivateProfileStringW(L"ui", keys[i], buf, ini);
  }

  profile_store(pool_current());
  pools_save();
  profiles_save();
}

/* ---------- unit picker ---------- */
static int unit_row_height(void) { return S(24); }

static int unit_row_at(HWND h, int y) {
  int row_h = unit_row_height();
  RECT rc;
  GetClientRect(h, &rc);
  if (y < 1 || y >= rc.bottom - 1) return -1;
  int idx = (y - 1) / row_h;
  return idx >= 0 && idx <= 5 ? idx : -1;
}

static int unit_popup_index(void) {
  return unit_popup_kind ? A.autostop_unit : A.unit_index;
}

static int *unit_hover_slot(void) {
  return unit_popup_kind ? &A.stop_unit_hover : &A.unit_hover;
}

static HWND unit_popup_control(void) {
  return unit_popup_kind ? A.stop_unit : A.unit;
}

static void close_unit_popup(void) {
  HWND h = A.unit_popup;
  if (!h) return;
  HWND ctl = unit_popup_control();
  A.unit_popup = NULL;
  unit_popup_ready = FALSE;
  focus_to_unit = TRUE;
  DestroyWindow(h);
  focus_to_unit = FALSE;
  if (ctl && IsWindowVisible(ctl)) SetFocus(ctl);
}

static void choose_unit(int idx) {
  if (idx < 0 || idx > 5) return;
  HWND ctl = unit_popup_control();
  if (unit_popup_kind) A.autostop_unit = idx;
  else A.unit_index = idx;
  if (ctl) {
    SetWindowTextW(ctl, UNIT_NAMES[idx]);
    InvalidateRect(ctl, NULL, TRUE);
  }
  save_settings();
  wchar_t msg[96];
  if (unit_popup_kind)
    StringCchPrintfW(msg, 96, L"Auto-stop unit set to %s.", UNIT_NAMES[idx]);
  else
    StringCchPrintfW(msg, 96, L"Delay unit set to %s.", UNIT_NAMES[idx]);
  set_status(msg, TONE_MUTED);
  close_unit_popup();
}

static LRESULT CALLBACK unit_popup_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      RECT rc;
      GetClientRect(hwnd, &rc);
      d2_begin(dc);
      aa_widget(dc, rc, radius_card(), CLR_BG, CLR_PANEL, CLR_BORDER);
      int row_h = unit_row_height();
      int cur = unit_popup_index();
      int hov = *unit_hover_slot();
      for (int i = 0; i < 6; i++) {
        RECT r = { 1, 1 + i * row_h, rc.right - 1, 1 + (i + 1) * row_h };
        if (i == hov) fill_rect(dc, r, A.b_panel2);
        if (i == cur) {
          RECT bar = { r.left, r.top + S(3), r.left + S(2), r.bottom - S(3) };
          fill_rect(dc, bar, A.b_accent);
        }
        RECT tr = { r.left + S(10), r.top, r.right - S(6), r.bottom };
        draw_str(dc, UNIT_NAMES[i], tr, A.f_body,
            i == cur ? CLR_TEXT : CLR_MUTED,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        if (i < 5)
          hline(dc, r.left + S(8), r.bottom, r.right - r.left - S(16), CLR_DIVIDER);
      }
      d2_end();
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_MOUSEMOVE: {
      int idx = unit_row_at(hwnd, GET_Y_LPARAM(lp));
      int *hov = unit_hover_slot();
      if (idx != *hov) {
        *hov = idx;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      return 0;
    }
    case WM_LBUTTONDOWN:
      SetCapture(hwnd);
      return 0;
    case WM_LBUTTONUP: {
      ReleaseCapture();
      int idx = unit_row_at(hwnd, GET_Y_LPARAM(lp));
      if (idx >= 0) choose_unit(idx);
      else close_unit_popup();
      return 0;
    }
    case WM_KEYDOWN: {
      int *hov = unit_hover_slot();
      int idx = *hov;
      if (wp == VK_UP) idx = idx <= 0 ? 5 : idx - 1;
      else if (wp == VK_DOWN) idx = idx >= 5 ? 0 : idx + 1;
      else if (wp == VK_HOME) idx = 0;
      else if (wp == VK_END) idx = 5;
      else if (wp == VK_RETURN) { choose_unit(*hov); return 0; }
      else if (wp == VK_ESCAPE) { close_unit_popup(); return 0; }
      else return 0;
      if (idx != *hov) {
        *hov = idx;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      return 0;
    }
    case WM_ACTIVATE:
      if (unit_popup_ready && LOWORD(wp) == WA_INACTIVE) close_unit_popup();
      return 0;
    case WM_KILLFOCUS:
      if (unit_popup_ready) close_unit_popup();
      return 0;
    case WM_DESTROY:
      if (A.unit_popup == hwnd) A.unit_popup = NULL;
      unit_popup_ready = FALSE;
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

static void open_unit_popup(int kind) {
  if (A.unit_popup) {
    BOOL same = unit_popup_kind == kind;
    close_unit_popup();
    if (same) return;
  }
  close_choice_popup();
  close_pool_popup();
  unit_popup_kind = kind ? 1 : 0;
  HWND ctl = unit_popup_control();
  if (!ctl) return;
  RECT b, wa;
  GetWindowRect(ctl, &b);
  work_area(&wa);
  int row_h = unit_row_height();
  int w = b.right - b.left;
  int h = row_h * 6 + 2;
  int x = b.left;
  int y = b.bottom + S(2);
  if (y + h > wa.bottom) y = b.top - h - S(2);
  A.unit_popup = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
      L"BlurtUnitPopup", L"", WS_POPUP, x, y, w, h, A.hwnd, NULL,
      GetModuleHandleW(NULL), NULL);
  if (!A.unit_popup) return;
  *unit_hover_slot() = unit_popup_index();
  unit_popup_ready = FALSE;
  ShowWindow(A.unit_popup, SW_SHOW);
  SetFocus(A.unit_popup);
  unit_popup_ready = TRUE;
  InvalidateRect(A.unit_popup, NULL, TRUE);
}

/* ---------- order / typing picker ---------- */
static int choice_row_height(void) { return S(30); }

static int choice_count(void) { return choice_kind == 1 ? 3 : 2; }

static const wchar_t *choice_label(int idx) {
  static const wchar_t *order[3] = { L"Sequential", L"Random", L"Shuffle" };
  static const wchar_t *typing[2] = { L"Simulated keystrokes", L"Clipboard paste" };
  if (choice_kind == 1) return (idx >= 0 && idx < 3) ? order[idx] : L"";
  return (idx >= 0 && idx < 2) ? typing[idx] : L"";
}

static int choice_current(void) {
  return choice_kind == 1 ? A.order_index : (A.paste_mode ? 1 : 0);
}

static int choice_row_at(HWND h, int y) {
  int row_h = choice_row_height();
  RECT rc;
  GetClientRect(h, &rc);
  if (y < 1 || y >= rc.bottom - 1) return -1;
  int idx = (y - 1) / row_h;
  return idx >= 0 && idx < choice_count() ? idx : -1;
}

static void close_choice_popup(void) {
  HWND h = A.order_popup;
  if (!h) return;
  A.order_popup = NULL;
  choice_popup_ready = FALSE;
  DestroyWindow(h);
}

static void choose_run_option(int idx) {
  int kind = choice_kind;
  close_choice_popup();
  if (kind == 1) {
    if (idx < 0 || idx > 2) return;
    A.order_index = idx;
    static const wchar_t *names[3] = { L"Sequential", L"Random", L"Shuffle" };
    wchar_t msg[96];
    StringCchPrintfW(msg, 96, L"Send order set to %s.", names[idx]);
    set_status(msg, TONE_MUTED);
  } else {
    if (idx < 0 || idx > 1) return;
    A.paste_mode = idx == 1;
    set_status(A.paste_mode ? L"Typing mode set to clipboard paste."
                            : L"Typing mode set to simulated keystrokes.", TONE_MUTED);
  }
  refresh_run_options();
  save_settings();
  SetFocus(A.text);
}

static LRESULT CALLBACK choice_popup_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      RECT rc;
      GetClientRect(hwnd, &rc);
      d2_begin(dc);
      aa_widget(dc, rc, radius_card(), CLR_BG, CLR_PANEL, CLR_BORDER);
      int row_h = choice_row_height();
      for (int i = 0; i < choice_count(); i++) {
        RECT row = { 1, 1 + i * row_h, rc.right - 1, 1 + (i + 1) * row_h };
        if (i == choice_hover) fill_rect(dc, row, A.b_panel2);
        if (i == choice_current()) {
          RECT bar = { row.left, row.top + S(4), row.left + S(3), row.bottom - S(4) };
          fill_rect(dc, bar, A.b_accent);
        }
        RECT tr = { row.left + S(12), row.top, row.right - S(8), row.bottom };
        draw_str(dc, choice_label(i), tr, A.f_body,
            i == choice_current() ? CLR_TEXT : CLR_MUTED,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        if (i + 1 < choice_count())
          hline(dc, row.left + S(8), row.bottom, row.right - row.left - S(16), CLR_DIVIDER);
      }
      d2_end();
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_ERASEBKGND:
      return 1;
    case WM_MOUSEMOVE: {
      int idx = choice_row_at(hwnd, GET_Y_LPARAM(lp));
      if (idx != choice_hover) {
        choice_hover = idx;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      TRACKMOUSEEVENT tme;
      ZeroMemory(&tme, sizeof(tme));
      tme.cbSize = sizeof(tme);
      tme.dwFlags = TME_LEAVE;
      tme.hwndTrack = hwnd;
      TrackMouseEvent(&tme);
      return 0;
    }
    case WM_MOUSELEAVE:
      if (choice_hover != -1) {
        choice_hover = -1;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      return 0;
    case WM_SETCURSOR:
      if (LOWORD(lp) == HTCLIENT) {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hwnd, &pt);
        SetCursor(LoadCursorW(NULL,
            choice_row_at(hwnd, pt.y) >= 0 ? IDC_HAND : IDC_ARROW));
        return TRUE;
      }
      break;
    case WM_LBUTTONDOWN:
      SetCapture(hwnd);
      return 0;
    case WM_LBUTTONUP: {
      ReleaseCapture();
      int idx = choice_row_at(hwnd, GET_Y_LPARAM(lp));
      if (idx >= 0) choose_run_option(idx);
      else close_choice_popup();
      return 0;
    }
    case WM_KEYDOWN: {
      int idx = choice_hover;
      if (wp == VK_UP) idx = idx <= 0 ? choice_count() - 1 : idx - 1;
      else if (wp == VK_DOWN) idx = idx >= choice_count() - 1 ? 0 : idx + 1;
      else if (wp == VK_HOME) idx = 0;
      else if (wp == VK_END) idx = choice_count() - 1;
      else if (wp == VK_RETURN) { choose_run_option(choice_hover); return 0; }
      else if (wp == VK_ESCAPE) { close_choice_popup(); SetFocus(A.text); return 0; }
      else return 0;
      if (idx != choice_hover) {
        choice_hover = idx;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      return 0;
    }
    case WM_ACTIVATE:
      if (choice_popup_ready && LOWORD(wp) == WA_INACTIVE) close_choice_popup();
      return 0;
    case WM_KILLFOCUS:
      if (choice_popup_ready) close_choice_popup();
      return 0;
    case WM_DESTROY:
      if (A.order_popup == hwnd) A.order_popup = NULL;
      choice_popup_ready = FALSE;
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

static void open_choice_popup(int kind, HWND anchor) {
  if (A.order_popup) {
    BOOL same = choice_kind == kind;
    close_choice_popup();
    if (same) { SetFocus(A.text); return; }
  }
  if (A.unit_popup) close_unit_popup();
  close_pool_popup();
  choice_kind = kind;
  choice_hover = choice_current();
  RECT b, wa;
  GetWindowRect(anchor, &b);
  work_area(&wa);
  int row_h = choice_row_height();
  int count = choice_count();
  int w = b.right - b.left;
  if (w < S(168)) w = S(168);
  int h = row_h * count + 2;
  int x = b.left;
  int y = b.bottom + S(2);
  if (y + h > wa.bottom - S(4)) y = b.top - h - S(2);
  if (y < wa.top + S(4)) y = wa.top + S(4);
  if (x + w > wa.right - S(4)) x = wa.right - S(4) - w;
  if (x < wa.left + S(4)) x = wa.left + S(4);
  A.order_popup = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
      CHOICE_POPUP_CLASS, L"", WS_POPUP, x, y, w, h, A.hwnd, NULL,
      GetModuleHandleW(NULL), NULL);
  if (!A.order_popup) return;
  choice_popup_ready = FALSE;
  ShowWindow(A.order_popup, SW_SHOW);
  SetFocus(A.order_popup);
  choice_popup_ready = TRUE;
  InvalidateRect(A.order_popup, NULL, TRUE);
}

/* ---------- tray, cues and options ---------- */
static void tray_sync(void) {
  if (!A.hwnd) return;
  BOOL want = TRUE;  /* notifications are always on, so the icon stays */
  NOTIFYICONDATAW nid;
  ZeroMemory(&nid, sizeof(nid));
  nid.cbSize = sizeof(nid);
  nid.hWnd = A.hwnd;
  nid.uID = g_tray_id;
  if (want && !A.tray_added) {
    nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    nid.uCallbackMessage = WM_APP_TRAY;
    nid.hIcon = LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(1));
    if (!nid.hIcon) nid.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    StringCchCopyW(nid.szTip, 128, L"Blurt - instant auto-typer");
    if (Shell_NotifyIconW(NIM_ADD, &nid)) A.tray_added = TRUE;
  } else if (!want && A.tray_added) {
    Shell_NotifyIconW(NIM_DELETE, &nid);
    A.tray_added = FALSE;
  }
}

static void tray_balloon(const wchar_t *title, const wchar_t *text, int kind) {
  if (!A.tray_added) return;
  NOTIFYICONDATAW nid;
  ZeroMemory(&nid, sizeof(nid));
  nid.cbSize = sizeof(nid);
  nid.hWnd = A.hwnd;
  nid.uID = g_tray_id;
  nid.uFlags = NIF_INFO;
  nid.dwInfoFlags = NIIF_RESPECT_QUIET_TIME |
      (kind == 2 ? NIIF_ERROR : (kind == 1 ? NIIF_WARNING : NIIF_INFO));
  StringCchCopyW(nid.szInfoTitle, 64, title ? title : L"Blurt");
  StringCchCopyW(nid.szInfo, 256, text ? text : L"");
  Shell_NotifyIconW(NIM_MODIFY, &nid);
}

static void cue_event(int kind, const wchar_t *title, const wchar_t *text) {
  if (A.cue_sound)
    MessageBeep(kind == 2 ? MB_ICONHAND : (kind == 1 ? MB_ICONEXCLAMATION : MB_OK));
  if (A.cue_flash) {
    FLASHWINFO fi;
    ZeroMemory(&fi, sizeof(fi));
    fi.cbSize = sizeof(fi);
    fi.hwnd = A.hwnd;
    fi.dwFlags = FLASHW_TRAY | FLASHW_TIMERNOFG;
    fi.uCount = 3;
    fi.dwTimeout = 0;
    FlashWindowEx(&fi);
  }
  tray_balloon(title, text, kind);
}

static void tray_show_window(void) {
  ShowWindow(A.hwnd, SW_SHOW);
  if (IsIconic(A.hwnd)) ShowWindow(A.hwnd, SW_RESTORE);
  SetForegroundWindow(A.hwnd);
  SetFocus(A.text);
}

static void tray_command(int cmd) {
  if (cmd == ID_TRAY_SHOW) {
    tray_show_window();
  } else if (cmd == ID_TRAY_START) {
    if (g_tray_prev && IsWindow(g_tray_prev) && !is_our_window(g_tray_prev)) {
      SetForegroundWindow(g_tray_prev);
      Sleep(80);
    }
    g_tray_start = TRUE;
    start_typing();
    g_tray_start = FALSE;
  } else if (cmd == ID_TRAY_PAUSE) {
    pause_typing();
  } else if (cmd == ID_TRAY_RESUME) {
    resume_typing();
  } else if (cmd == ID_TRAY_STOP) {
    stop_typing();
  } else if (cmd == ID_TRAY_QUIT) {
    A.quitting = TRUE;
    PostMessageW(A.hwnd, WM_CLOSE, 0, 0);
  } else if (cmd >= ID_TRAY_POOL_BASE) {
    int idx = cmd - ID_TRAY_POOL_BASE;
    if (idx >= 0 && idx < g_pool_count) pool_switch(idx, TRUE);
  }
}

static void tray_menu(void) {
  HMENU m = CreatePopupMenu();
  if (!m) return;
  AppendMenuW(m, MF_STRING, ID_TRAY_SHOW, L"Show Blurt");
  AppendMenuW(m, MF_SEPARATOR, 0, NULL);
  AppendMenuW(m, MF_STRING | ((A.running && !A.paused) ? MF_GRAYED : 0),
      ID_TRAY_START, L"Start");
  AppendMenuW(m, MF_STRING | ((A.running && !A.paused) ? 0 : MF_GRAYED),
      ID_TRAY_PAUSE, L"Pause");
  AppendMenuW(m, MF_STRING | ((A.running && A.paused) ? 0 : MF_GRAYED),
      ID_TRAY_RESUME, L"Resume");
  AppendMenuW(m, MF_STRING | (A.running ? 0 : MF_GRAYED),
      ID_TRAY_STOP, L"Stop");
  HMENU pools = CreatePopupMenu();
  if (pools) {
    for (int i = 0; i < g_pool_count; i++)
      AppendMenuW(pools, MF_STRING | (i == g_pool_index ? MF_CHECKED : 0),
          ID_TRAY_POOL_BASE + i, g_pools[i].name ? g_pools[i].name : L"Pool");
    AppendMenuW(m, MF_POPUP, (UINT_PTR)pools, L"Switch Pool");
  }
  AppendMenuW(m, MF_SEPARATOR, 0, NULL);
  AppendMenuW(m, MF_STRING, ID_TRAY_QUIT, L"Quit Blurt");
  POINT pt;
  GetCursorPos(&pt);
  g_tray_prev = GetForegroundWindow();
  SetForegroundWindow(A.hwnd);
  int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
      pt.x, pt.y, 0, A.hwnd, NULL);
  DestroyMenu(m);
  PostMessageW(A.hwnd, WM_NULL, 0, 0);
  if (cmd) tray_command(cmd);
}

static void options_commit(void) {
  if (A.edit_stop_mins)
    A.autostop_mins = read_int(A.edit_stop_mins, 0, 0, 100000);
  if (A.edit_stop_msgs)
    A.autostop_msgs = read_int(A.edit_stop_msgs, 0, 0, 100000000);
  save_settings();
}

/* ---------- about / shortcuts popup ---------- */
static int about_state_kind(void) {
  if (A.update_ready) return 4;
  if (A.update_checking) return 1;
  return A.update_state;
}

static void about_status_text(wchar_t *buf, int cch) {
  switch (about_state_kind()) {
    case 1: StringCchCopyW(buf, cch, L"Checking for updates..."); break;
    case 2: StringCchCopyW(buf, cch, L"Blurt is up to date."); break;
    case 3: StringCchCopyW(buf, cch, L"Could not check for updates."); break;
    case 4: StringCchCopyW(buf, cch,
                L"Update downloaded. It installs when no run is active."); break;
    default: StringCchCopyW(buf, cch, L"Check now for a newer release."); break;
  }
}

static COLORREF about_status_color(void) {
  switch (about_state_kind()) {
    case 1: return CLR_ACCENT;
    case 2: return CLR_MUTED;
    case 3: return CLR_WARN;
    case 4: return CLR_OK;
    default: return CLR_FAINT;
  }
}

static const wchar_t *about_whats_new(void) {
  return L"Direct2D + DirectWrite rendering: antialiased rounded geometry, unified regular-weight text, and crisp DPI-aware cards.";
}

static void about_layout(HWND hwnd) {
  RECT rc;
  GetClientRect(hwnd, &rc);
  int pad = S(16);
  int footer_h = S(46);
  int footer_y = rc.bottom - footer_h;
  set_rect(&about_rc_close, rc.right - pad - S(78), footer_y + S(9),
      rc.right - pad, footer_y + S(37));
  set_rect(&about_rc_check, about_rc_close.left - S(10) - S(112),
      footer_y + S(9), about_rc_close.left - S(10), footer_y + S(37));
}

static void about_paint(HWND hwnd, HDC dc, RECT rc) {
  about_layout(hwnd);
  aa_widget(dc, rc, radius_card(), CLR_BG, CLR_PANEL, CLR_BORDER);
  int pad = S(16);

  RECT title = { pad, S(12), rc.right - pad, S(38) };
  wchar_t heading[64];
  StringCchPrintfW(heading, 64, L"Blurt %s", APP_VERSION);
  draw_str(dc, heading, title, A.f_title, CLR_TEXT,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);

  RECT note = { pad, S(42), rc.right - pad, S(62) };
  wchar_t status[128];
  about_status_text(status, 128);
  draw_str(dc, status, note, A.f_sub, about_status_color(),
      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  hline(dc, pad, S(70), rc.right - pad * 2, CLR_DIVIDER);

  RECT slabel = { pad, S(78), rc.right - pad, S(94) };
  draw_str(dc, L"SHORTCUTS", slabel, A.f_sub, CLR_MUTED,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);

  static const wchar_t *rows[3] = {
    L"F8  Start          F9  Stop",
    L"F10  Pause         F11  Resume",
    L"Ctrl+F  Find       Ctrl+Z / Ctrl+Y  Undo / Redo"
  };
  for (int i = 0; i < 3; i++) {
    RECT r = { pad, S(98 + i * 19), rc.right - pad, S(116 + i * 19) };
    draw_str(dc, rows[i], r, A.f_body, CLR_TEXT,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  }

  hline(dc, pad, S(162), rc.right - pad * 2, CLR_DIVIDER);
  RECT wlabel = { pad, S(170), rc.right - pad, S(186) };
  wchar_t wtitle[64];
  StringCchPrintfW(wtitle, 64, L"WHAT'S NEW IN %s", APP_VERSION);
  draw_str(dc, wtitle, wlabel, A.f_sub, CLR_MUTED,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  RECT body = { pad, S(190), rc.right - pad, S(238) };
  draw_str(dc, about_whats_new(), body, A.f_sub, CLR_MUTED,
      DT_LEFT | DT_TOP | DT_WORDBREAK);

  int footer_y = rc.bottom - S(46);
  hline(dc, pad, footer_y, rc.right - pad * 2, CLR_DIVIDER);
  BOOL check_hot = about_hover == 100;
  aa_widget(dc, about_rc_check, radius_ctrl(), CLR_PANEL,
      check_hot ? CLR_PANEL2 : CLR_EDIT,
      check_hot ? CLR_ACCENT : CLR_BORDER);
  draw_str(dc, L"Check now", about_rc_check, A.f_button,
      check_hot ? CLR_TEXT : CLR_MUTED,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  BOOL close_hot = about_hover == 101;
  aa_widget(dc, about_rc_close, radius_ctrl(), CLR_PANEL, CLR_PANEL2,
      close_hot ? CLR_ACCENT : CLR_BORDER);
  draw_str(dc, L"Done", about_rc_close, A.f_button,
      close_hot ? CLR_TEXT : CLR_MUTED,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

static LRESULT CALLBACK about_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      RECT rc;
      GetClientRect(hwnd, &rc);
      d2_begin(dc);
      about_paint(hwnd, dc, rc);
      d2_end();
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_MOUSEMOVE: {
      POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
      int hover = -1;
      if (PtInRect(&about_rc_check, pt)) hover = 100;
      else if (PtInRect(&about_rc_close, pt)) hover = 101;
      if (hover != about_hover) {
        about_hover = hover;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      TRACKMOUSEEVENT tme;
      ZeroMemory(&tme, sizeof(tme));
      tme.cbSize = sizeof(tme);
      tme.dwFlags = TME_LEAVE;
      tme.hwndTrack = hwnd;
      TrackMouseEvent(&tme);
      return 0;
    }
    case WM_MOUSELEAVE:
      if (about_hover != -1) {
        about_hover = -1;
        InvalidateRect(hwnd, NULL, FALSE);
      }
      return 0;
    case WM_SETCURSOR:
      if (LOWORD(lp) == HTCLIENT) {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hwnd, &pt);
        SetCursor(LoadCursorW(NULL,
            (PtInRect(&about_rc_check, pt) || PtInRect(&about_rc_close, pt))
                ? IDC_HAND : IDC_ARROW));
        return TRUE;
      }
      break;
    case WM_LBUTTONUP: {
      POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
      if (PtInRect(&about_rc_close, pt)) {
        close_about_popup();
        return 0;
      }
      if (PtInRect(&about_rc_check, pt)) {
        if (request_update_check()) {
          A.update_checking = TRUE;
          A.update_state = 1;
          set_status(L"Checking for updates...", TONE_BUSY);
          about_invalidate();
        } else if (!A.update_checking && !A.update_ready) {
          set_status(L"Update check already requested. Try again shortly.", TONE_MUTED);
        }
        return 0;
      }
      return 0;
    }
    case WM_KEYDOWN:
      if (wp == VK_ESCAPE) {
        close_about_popup();
        return 0;
      }
      return 0;
    case WM_ACTIVATE:
      if (about_ready && LOWORD(wp) == WA_INACTIVE) close_about_popup();
      return 0;
    case WM_DESTROY:
      if (about_popup == hwnd) {
        about_popup = NULL;
        about_ready = FALSE;
      }
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

static void close_about_popup(void) {
  HWND h = about_popup;
  if (!h) return;
  about_popup = NULL;
  about_ready = FALSE;
  DestroyWindow(h);
  SetFocus(A.text);
}

static void open_about_popup(void) {
  if (about_popup) return;
  close_unit_popup();
  close_choice_popup();
  close_pool_popup();
  RECT b = A.rc_version;
  POINT tl = { b.left, b.bottom };
  ClientToScreen(A.hwnd, &tl);
  RECT wa;
  work_area(&wa);
  int w = S(392);
  int h = S(310);
  int x = tl.x - w + (b.right - b.left);
  int y = tl.y + S(4);
  if (x + w > wa.right - S(4)) x = wa.right - S(4) - w;
  if (x < wa.left + S(4)) x = wa.left + S(4);
  if (y + h > wa.bottom - S(4)) y = tl.y - (b.bottom - b.top) - h - S(6);
  if (y < wa.top + S(4)) y = wa.top + S(4);
  about_hover = -1;
  about_popup = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
      ABOUT_CLASS, L"", WS_POPUP, x, y, w, h, A.hwnd, NULL,
      GetModuleHandleW(NULL), NULL);
  if (!about_popup) return;
  about_ready = FALSE;
  ShowWindow(about_popup, SW_SHOW);
  SetFocus(about_popup);
  about_ready = TRUE;
  InvalidateRect(about_popup, NULL, TRUE);
}

static void toggle_about_popup(void) {
  if (about_popup) {
    close_about_popup();
    return;
  }
  open_about_popup();
  if (request_update_check()) {
    A.update_checking = TRUE;
    A.update_state = 1;
    set_status(L"Checking for updates...", TONE_BUSY);
    about_invalidate();
  } else if (!A.update_checking && !A.update_ready) {
    set_status(L"Update check already requested. Try again shortly.", TONE_MUTED);
  }
}

static void about_invalidate(void) {
  if (about_popup) InvalidateRect(about_popup, NULL, FALSE);
}

/* ---------- coordinate click sequence editor ---------- */
static void click_notice_invalidate(void) {
  if (!click_popup) return;
  RECT rc;
  GetClientRect(click_popup, &rc);
  int pad = S(16);
  RECT sub = { pad, S(35), rc.right - pad, S(54) };
  InvalidateRect(click_popup, &sub, FALSE);
}

static BOOL click_hot_rect(int id, RECT *r) {
  switch (id) {
    case 20: *r = click_rc_enable; return TRUE;
    case 21: *r = click_rc_unit; return TRUE;
    case 22: *r = click_rc_capture; return TRUE;
    case 30: *r = click_rc_add; return TRUE;
    case 31: *r = click_rc_apply; return TRUE;
    case 32: *r = click_rc_up; return TRUE;
    case 33: *r = click_rc_down; return TRUE;
    case 34: *r = click_rc_del; return TRUE;
    case 35: *r = click_rc_done; return TRUE;
    case 40: case 41: case 42: *r = click_rc_when[id - 40]; return TRUE;
    default:
      if (id >= 100 && id < 100 + CLICK_ROWS) {
        *r = click_row_rc[id - 100];
        return TRUE;
      }
      return FALSE;
  }
}

static int click_hit_test(POINT pt) {
  if (PtInRect(&click_rc_enable, pt)) return 20;
  if (PtInRect(&click_rc_unit, pt)) return 21;
  if (PtInRect(&click_rc_capture, pt)) return 22;
  for (int i = 0; i < 3; i++)
    if (PtInRect(&click_rc_when[i], pt)) return 40 + i;
  if (PtInRect(&click_rc_add, pt)) return 30;
  if (PtInRect(&click_rc_apply, pt)) return 31;
  if (PtInRect(&click_rc_up, pt)) return 32;
  if (PtInRect(&click_rc_down, pt)) return 33;
  if (PtInRect(&click_rc_del, pt)) return 34;
  if (PtInRect(&click_rc_done, pt)) return 35;
  for (int i = 0; i < CLICK_ROWS; i++)
    if (PtInRect(&click_row_rc[i], pt)) return 100 + i;
  return -1;
}

static void click_notice_set(const wchar_t *text, int tone) {
  StringCchCopyW(click_notice, 160, text ? text : L"");
  click_notice_tone = tone;
  click_notice_invalidate();
}

static int click_enabled_count(void) {
  int n = 0;
  for (int i = 0; i < g_click_count; i++)
    if (g_clicks[i].enabled) n++;
  return n;
}

static void click_set_text_if_changed(HWND h, const wchar_t *text) {
  if (!h) return;
  wchar_t cur[48];
  GetWindowTextW(h, cur, 48);
  if (wcscmp(cur, text) != 0) SetWindowTextW(h, text);
}

static void click_fields_from_sel(void) {
  if (!click_x_edit || !click_y_edit || !click_delay_edit) return;
  if (click_sel < 0 || click_sel >= g_click_count) return;
  ClickStep *s = &g_clicks[click_sel];
  wchar_t b[32];
  StringCchPrintfW(b, 32, L"%d", s->x);
  click_set_text_if_changed(click_x_edit, b);
  StringCchPrintfW(b, 32, L"%d", s->y);
  click_set_text_if_changed(click_y_edit, b);
  int shown = g_click_unit ? (s->delay_ms + 500) / 1000 : s->delay_ms;
  StringCchPrintfW(b, 32, L"%d", shown);
  click_set_text_if_changed(click_delay_edit, b);
}

static BOOL click_read_fields(int *x, int *y, int *delay_ms) {
  wchar_t b[48];
  if (!click_x_edit || !click_y_edit || !click_delay_edit) return FALSE;
  GetWindowTextW(click_x_edit, b, 48);
  if (!b[0] || (b[0] == L'-' && !b[1])) return FALSE;
  *x = _wtoi(b);
  GetWindowTextW(click_y_edit, b, 48);
  if (!b[0] || (b[0] == L'-' && !b[1])) return FALSE;
  *y = _wtoi(b);
  GetWindowTextW(click_delay_edit, b, 48);
  int v = b[0] ? _wtoi(b) : 0;
  if (v < 0) v = 0;
  if (g_click_unit) {
    if (v > 3600) v = 3600;
    v *= 1000;
  } else if (v > 3600000) {
    v = 3600000;
  }
  *delay_ms = v;
  return TRUE;
}

static void click_scroll_to_sel(void) {
  if (click_sel < 0) return;
  if (click_sel < click_scroll) click_scroll = click_sel;
  if (click_sel >= click_scroll + CLICK_ROWS)
    click_scroll = click_sel - CLICK_ROWS + 1;
  int maxs = g_click_count - CLICK_ROWS;
  if (maxs < 0) maxs = 0;
  if (click_scroll > maxs) click_scroll = maxs;
  if (click_scroll < 0) click_scroll = 0;
}

static BOOL click_commit(BOOL append) {
  int x, y, d;
  if (!click_read_fields(&x, &y, &d)) {
    click_notice_set(L"Enter both an X and a Y screen coordinate.", TONE_WARN);
    return FALSE;
  }
  if (append) {
    if (g_click_count >= CLICK_MAX) {
      click_notice_set(L"You can store up to 32 click steps.", TONE_WARN);
      return FALSE;
    }
    ClickStep *s = &g_clicks[g_click_count];
    s->x = x;
    s->y = y;
    s->delay_ms = d;
    s->enabled = TRUE;
    click_sel = g_click_count;
    g_click_count++;
    click_notice_set(L"Step added. Use Add step for another, or Done to finish.",
        TONE_OK);
  } else {
    if (click_sel < 0 || click_sel >= g_click_count) {
      click_notice_set(L"Select a step or press Add step.", TONE_WARN);
      return FALSE;
    }
    ClickStep *s = &g_clicks[click_sel];
    s->x = x;
    s->y = y;
    s->delay_ms = d;
    click_notice_set(L"Step updated.", TONE_OK);
  }
  click_scroll_to_sel();
  save_settings();
  refresh_click_label();
  if (click_popup) InvalidateRect(click_popup, &click_rc_list, FALSE);
  return TRUE;
}

static void click_toggle_unit(void) {
  wchar_t b[48];
  GetWindowTextW(click_delay_edit, b, 48);
  int v = b[0] ? _wtoi(b) : 0;
  if (v < 0) v = 0;
  int ms = g_click_unit ? v * 1000 : v;
  g_click_unit = !g_click_unit;
  int shown = g_click_unit ? (ms + 500) / 1000 : ms;
  StringCchPrintfW(b, 48, L"%d", shown);
  SetWindowTextW(click_delay_edit, b);
  click_notice_set(g_click_unit
      ? L"Delays are now shown in seconds." : L"Delays are now shown in milliseconds.",
      TONE_MUTED);
  save_settings();
  if (click_popup) {
    RECT dl = { click_rc_delay.left, click_rc_delay.top - S(14),
                click_rc_delay.right, click_rc_delay.top };
    InvalidateRect(click_popup, &click_rc_unit, FALSE);
    InvalidateRect(click_popup, &dl, FALSE);
  }
}

static void click_arm_capture(void) {
  if (!click_popup) return;
  click_capture_armed = TRUE;
  click_capture_down = (GetAsyncKeyState(VK_F8) & 0x8000) != 0;
  SetTimer(click_popup, 1, 50, NULL);
  SetFocus(click_popup);
  click_notice_set(L"Move the pointer over the target, then press F8. Esc cancels.",
      TONE_BUSY);
}

static void click_stop_capture(BOOL cancelled) {
  if (!click_capture_armed && !click_capture_down) return;
  click_capture_armed = FALSE;
  click_capture_down = FALSE;
  if (click_popup) KillTimer(click_popup, 1);
  if (cancelled)
    click_notice_set(L"Capture cancelled.", TONE_MUTED);
}

static void click_do_capture(void) {
  POINT p;
  if (!GetCursorPos(&p)) {
    click_stop_capture(TRUE);
    return;
  }
  wchar_t b[32];
  StringCchPrintfW(b, 32, L"%d", (int)p.x);
  click_set_text_if_changed(click_x_edit, b);
  StringCchPrintfW(b, 32, L"%d", (int)p.y);
  click_set_text_if_changed(click_y_edit, b);
  click_stop_capture(FALSE);
  /* Commit the captured coordinates immediately into the step list so app
     state, persisted config and the main-card "Click steps (N)" stay synced. */
  BOOL appended = (click_sel < 0 || click_sel >= g_click_count);
  if (!click_commit(appended)) {
    SetFocus(click_delay_edit);
    return;
  }
  click_fields_from_sel();
  wchar_t msg[128];
  StringCchPrintfW(msg, 128, L"Captured %d, %d. Step %d %s.",
      (int)p.x, (int)p.y, click_sel + 1, appended ? L"added" : L"updated");
  click_notice_set(msg, TONE_OK);
  SetFocus(click_delay_edit);
}

static const wchar_t *click_when_text(int when) {
  if (when == 1) return L"Start of each loop";
  if (when == 2) return L"After each message";
  return L"Before run starts";
}

static void click_layout(HWND hwnd) {
  RECT rc;
  GetClientRect(hwnd, &rc);
  int pad = S(16);
  int top = S(62);
  set_rect(&click_rc_enable, pad, top, pad + S(330), top + S(26));

  int list_top = top + S(36);
  int row_h = S(28);
  set_rect(&click_rc_list, pad, list_top, rc.right - pad,
      list_top + row_h * CLICK_ROWS + 2);
  for (int i = 0; i < CLICK_ROWS; i++) {
    click_row_rc[i].left = click_rc_list.left + 1;
    click_row_rc[i].right = click_rc_list.right - 1;
    click_row_rc[i].top = click_rc_list.top + 1 + i * row_h;
    click_row_rc[i].bottom = click_row_rc[i].top + row_h;
  }

  int fy = click_rc_list.bottom + S(8);
  int ey = fy + S(16);
  int eh = S(26);
  int fx = pad;
  set_rect(&click_rc_x, fx, ey, fx + S(76), ey + eh);
  fx = click_rc_x.right + S(10);
  set_rect(&click_rc_y, fx, ey, fx + S(76), ey + eh);
  fx = click_rc_y.right + S(14);
  set_rect(&click_rc_delay, fx, ey, fx + S(76), ey + eh);
  set_rect(&click_rc_unit, click_rc_delay.right + S(8), ey,
      click_rc_delay.right + S(8) + S(48), ey + eh);
  set_rect(&click_rc_capture, click_rc_unit.right + S(12), ey,
      click_rc_unit.right + S(12) + S(120), ey + eh);

  if (click_x_edit && click_y_edit && click_delay_edit) {
    MoveWindow(click_x_edit, click_rc_x.left + 1, click_rc_x.top + 1,
        click_rc_x.right - click_rc_x.left - 2,
        click_rc_x.bottom - click_rc_x.top - 2, TRUE);
    MoveWindow(click_y_edit, click_rc_y.left + 1, click_rc_y.top + 1,
        click_rc_y.right - click_rc_y.left - 2,
        click_rc_y.bottom - click_rc_y.top - 2, TRUE);
    MoveWindow(click_delay_edit, click_rc_delay.left + 1,
        click_rc_delay.top + 1,
        click_rc_delay.right - click_rc_delay.left - 2,
        click_rc_delay.bottom - click_rc_delay.top - 2, TRUE);
  }

  int ty = ey + eh + S(16);
  HDC dc = GetDC(hwnd);
  int when_w[3];
  when_w[0] = text_w(dc, A.f_sub, L"Before run starts") + S(22);
  when_w[1] = text_w(dc, A.f_sub, L"Start of each loop") + S(22);
  when_w[2] = text_w(dc, A.f_sub, L"After each message") + S(22);
  int label_w = text_w(dc, A.f_sub, L"Trigger") + S(10);
  ReleaseDC(hwnd, dc);
  set_rect(&click_rc_when_label, pad, ty, pad + label_w, ty + S(26));
  int wx = pad + label_w + S(6);
  for (int i = 0; i < 3; i++) {
    set_rect(&click_rc_when[i], wx, ty, wx + when_w[i], ty + S(26));
    wx += when_w[i] + S(8);
  }

  int ay = ty + S(26) + S(14);
  int ax = pad;
  set_rect(&click_rc_add, ax, ay, ax + S(86), ay + S(30));
  ax = click_rc_add.right + S(8);
  set_rect(&click_rc_apply, ax, ay, ax + S(70), ay + S(30));
  ax = click_rc_apply.right + S(8);
  set_rect(&click_rc_up, ax, ay, ax + S(54), ay + S(30));
  ax = click_rc_up.right + S(8);
  set_rect(&click_rc_down, ax, ay, ax + S(62), ay + S(30));
  ax = click_rc_down.right + S(8);
  set_rect(&click_rc_del, ax, ay, ax + S(66), ay + S(30));

  int footer_y = rc.bottom - S(50);
  set_rect(&click_rc_done, rc.right - pad - S(78), footer_y + S(10),
      rc.right - pad, footer_y + S(38));
}

static void click_paint(HWND hwnd, HDC dc, RECT rc) {
  (void)hwnd;
  /* One single-pass AA card surface with the shared inset border helper. */
  aa_widget(dc, rc, radius_card(), CLR_BG, CLR_PANEL, CLR_BORDER);
  int pad = S(16);

  RECT title = { pad, S(10), rc.right - pad, S(34) };
  draw_str(dc, L"Coordinate click steps", title, A.f_title, CLR_TEXT,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  RECT sub = { pad, S(35), rc.right - pad, S(54) };
  wchar_t subtext[160];
  if (click_notice[0])
    StringCchCopyW(subtext, 160, click_notice);
  else
    StringCchPrintfW(subtext, 160, L"Clicks run: %s.",
        click_when_text(g_click_when));
  draw_str(dc, subtext, sub, A.f_sub,
      click_notice[0] ? tone_color(click_notice_tone) : CLR_FAINT,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  /* Enable checkbox */
  BOOL hot = hot_id == 20;
  int box = S(14);
  RECT b = { click_rc_enable.left, click_rc_enable.top + S(6),
             click_rc_enable.left + box, click_rc_enable.top + S(6) + box };
  aa_widget(dc, b, S(4), CLR_PANEL, g_click_on ? CLR_ACCENT : CLR_EDIT,
      g_click_on ? CLR_ACCENT : CLR_BORDER);
  if (g_click_on) {
    POINT chk[3] = {
      { b.left + S(3), b.top + S(7) },
      { b.left + S(6), b.top + S(10) },
      { b.left + S(11), b.top + S(4) }
    };
    d2_lines(dc, chk, 3, CLR_DARK, (float)S(2));
  }
  RECT el = { b.right + S(8), click_rc_enable.top, click_rc_enable.right,
              click_rc_enable.bottom };
  wchar_t elabel[96];
  StringCchPrintfW(elabel, 96, L"Enable click steps (%d active)",
      click_enabled_count());
  draw_str(dc, elabel, el, A.f_body, hot ? CLR_TEXT : CLR_MUTED,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  /* Step list */
  aa_widget(dc, click_rc_list, radius_ctrl(), CLR_PANEL, CLR_EDIT, CLR_BORDER);
  if (g_click_count == 0) {
    RECT empty = click_rc_list;
    empty.left += S(12);
    empty.right -= S(12);
    draw_str(dc, L"No steps yet. Set X and Y, then press Add step.", empty,
        A.f_sub, CLR_FAINT, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  }
  int maxs = g_click_count - CLICK_ROWS;
  if (maxs < 0) maxs = 0;
  if (click_scroll > maxs) click_scroll = maxs;
  if (click_scroll < 0) click_scroll = 0;
  for (int i = 0; i < CLICK_ROWS; i++) {
    int idx = click_scroll + i;
    if (idx >= g_click_count) break;
    RECT row = click_row_rc[i];
    ClickStep *s = &g_clicks[idx];
    BOOL selected = idx == click_sel;
    COLORREF row_fill = CLR_EDIT;
    if (selected) row_fill = CLR_ACCENT_SOFT;
    else if (hot_id == 100 + i) row_fill = CLR_PANEL2;
    if (row_fill != CLR_EDIT)
      aa_widget(dc, row, S(4), CLR_EDIT, row_fill, row_fill);

    int cb = S(13);
    RECT box2 = { row.left + S(9), row.top + (row.bottom - row.top - cb) / 2,
                  row.left + S(9) + cb, row.top + (row.bottom - row.top - cb) / 2 + cb };
    aa_widget(dc, box2, S(4), row_fill,
        s->enabled ? CLR_ACCENT : CLR_EDIT,
        s->enabled ? CLR_ACCENT : CLR_BORDER);
    if (s->enabled) {
      POINT chk[3] = {
        { box2.left + S(3), box2.top + S(6) },
        { box2.left + S(5), box2.top + S(9) },
        { box2.left + S(10), box2.top + S(3) }
      };
      d2_lines(dc, chk, 3, CLR_DARK, (float)S(2));
    }

    wchar_t idxbuf[16];
    StringCchPrintfW(idxbuf, 16, L"%d.", idx + 1);
    RECT ir = { box2.right + S(8), row.top, box2.right + S(36), row.bottom };
    draw_str(dc, idxbuf, ir, A.f_body, s->enabled ? CLR_MUTED : CLR_FAINT,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    wchar_t coords[64];
    StringCchPrintfW(coords, 64, L"%d, %d", s->x, s->y);
    RECT cr = { ir.right, row.top, row.right - S(120), row.bottom };
    draw_str(dc, coords, cr, A.f_body, s->enabled ? CLR_TEXT : CLR_FAINT,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    int shown = g_click_unit ? (s->delay_ms + 500) / 1000 : s->delay_ms;
    wchar_t dbuf[48];
    if (shown == 0)
      StringCchCopyW(dbuf, 48, L"no delay");
    else
      StringCchPrintfW(dbuf, 48, L"wait %d %s", shown,
          g_click_unit ? L"s" : L"ms");
    RECT dr = { row.right - S(118), row.top, row.right - S(10), row.bottom };
    draw_str(dc, dbuf, dr, A.f_sub, s->enabled ? CLR_MUTED : CLR_FAINT,
        DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
  }
  if (g_click_count > CLICK_ROWS) {
    RECT hint = { click_rc_list.left + S(10), click_rc_list.bottom - S(14),
                  click_rc_list.right - S(10), click_rc_list.bottom - S(2) };
    wchar_t sb[64];
    StringCchPrintfW(sb, 64, L"Steps %d-%d of %d. Scroll for more.",
        click_scroll + 1,
        click_scroll + CLICK_ROWS > g_click_count ? g_click_count
                                                  : click_scroll + CLICK_ROWS,
        g_click_count);
    draw_str(dc, sb, hint, A.f_sub, CLR_FAINT,
        DT_RIGHT | DT_BOTTOM | DT_SINGLELINE);
  }

  /* The numeric fields sit on dark plates with a crisp AA inset edge. */
  RECT fields[3] = { click_rc_x, click_rc_y, click_rc_delay };
  for (int i = 0; i < 3; i++) {
    aa_border(dc, fields[i], radius_ctrl(), CLR_BORDER);
  }

  draw_str(dc, L"Trigger", click_rc_when_label, A.f_sub, CLR_MUTED,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  for (int i = 0; i < 3; i++) {
    BOOL selected = g_click_when == i;
    BOOL whot = hot_id == 40 + i;
    round_panel(dc, click_rc_when[i], radius_ctrl(),
        selected ? CLR_ACCENT_SOFT : CLR_PANEL2,
        selected || whot ? CLR_ACCENT : CLR_BORDER);
    draw_str(dc, click_when_text(i), click_rc_when[i], A.f_sub,
        selected || whot ? CLR_TEXT : CLR_MUTED,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  }

  /* Field labels */
  RECT lx = { click_rc_x.left, click_rc_x.top - S(14), click_rc_x.right,
              click_rc_x.top };
  RECT ly = { click_rc_y.left, click_rc_y.top - S(14), click_rc_y.right,
              click_rc_y.top };
  RECT ld = { click_rc_delay.left, click_rc_delay.top - S(14),
              click_rc_delay.right, click_rc_delay.top };
  draw_str(dc, L"X", lx, A.f_sub, CLR_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  draw_str(dc, L"Y", ly, A.f_sub, CLR_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  draw_str(dc, g_click_unit ? L"Delay (s)" : L"Delay (ms)", ld, A.f_sub, CLR_MUTED,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);

  BOOL uhot = hot_id == 21;
  round_panel(dc, click_rc_unit, radius_ctrl(), CLR_PANEL2,
      uhot ? CLR_ACCENT : CLR_BORDER);
  draw_str(dc, g_click_unit ? L"s" : L"ms", click_rc_unit, A.f_button,
      uhot ? CLR_TEXT : CLR_MUTED, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

  BOOL cap_hot = hot_id == 22;
  round_panel(dc, click_rc_capture, radius_ctrl(),
      click_capture_armed ? CLR_ACCENT_SOFT : CLR_PANEL2,
      click_capture_armed || cap_hot ? CLR_ACCENT : CLR_BORDER);
  draw_str(dc, click_capture_armed ? L"Press F8..." : L"Capture pointer",
      click_rc_capture, A.f_button,
      click_capture_armed || cap_hot ? CLR_TEXT : CLR_MUTED,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);

  struct { RECT *r; const wchar_t *s; int id; } acts[5] = {
    { &click_rc_add, L"Add step", 30 },
    { &click_rc_apply, L"Apply", 31 },
    { &click_rc_up, L"Up", 32 },
    { &click_rc_down, L"Down", 33 },
    { &click_rc_del, L"Delete", 34 },
  };
  for (int i = 0; i < 5; i++) {
    BOOL ah = hot_id == acts[i].id;
    round_panel(dc, *acts[i].r, radius_ctrl(), CLR_PANEL2,
        ah ? CLR_ACCENT : CLR_BORDER);
    draw_str(dc, acts[i].s, *acts[i].r, A.f_button,
        ah ? CLR_TEXT : CLR_MUTED,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  }

  int footer_y = rc.bottom - S(50);
  hline(dc, pad, footer_y, rc.right - pad * 2, CLR_DIVIDER);
  RECT fhint = { pad, footer_y + S(10), click_rc_done.left - S(12),
                 footer_y + S(38) };
  draw_str(dc, L"Click a row to edit it. The checkbox enables or disables a step.",
      fhint, A.f_sub, CLR_FAINT, DT_LEFT | DT_VCENTER | DT_SINGLELINE |
      DT_END_ELLIPSIS);
  BOOL done_hot = hot_id == 35;
  round_panel(dc, click_rc_done, radius_ctrl(), CLR_PANEL2,
      done_hot ? CLR_ACCENT : CLR_BORDER);
  draw_str(dc, L"Done", click_rc_done, A.f_button,
      done_hot ? CLR_TEXT : CLR_MUTED,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

static LRESULT CALLBACK click_edit_proc(HWND hwnd, UINT msg, WPARAM wp,
    LPARAM lp, UINT_PTR id, DWORD_PTR ref) {
  (void)id; (void)ref;
  if (msg == WM_KEYDOWN) {
    if (wp == VK_ESCAPE) {
      PostMessageW(GetParent(hwnd), WM_CLOSE, 0, 0);
      return 0;
    }
    if (wp == VK_RETURN) {
      PostMessageW(GetParent(hwnd), WM_COMMAND, MAKEWPARAM(1, 0), 0);
      return 0;
    }
  }
  if (msg == WM_MOUSEWHEEL) {
    PostMessageW(GetParent(hwnd), WM_MOUSEWHEEL, wp, lp);
    return 0;
  }
  if (msg == WM_NCDESTROY) RemoveWindowSubclass(hwnd, click_edit_proc, id);
  return DefSubclassProc(hwnd, msg, wp, lp);
}

static LRESULT CALLBACK click_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_CREATE: {
      click_x_edit = CreateWindowExW(0, L"EDIT", L"0",
          WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_CENTER | ES_AUTOHSCROLL,
          0, 0, 10, 10, hwnd, (HMENU)3001, GetModuleHandleW(NULL), NULL);
      click_y_edit = CreateWindowExW(0, L"EDIT", L"0",
          WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_CENTER | ES_AUTOHSCROLL,
          0, 0, 10, 10, hwnd, (HMENU)3002, GetModuleHandleW(NULL), NULL);
      click_delay_edit = CreateWindowExW(0, L"EDIT", L"0",
          WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER | ES_CENTER,
          0, 0, 10, 10, hwnd, (HMENU)3003, GetModuleHandleW(NULL), NULL);
      HWND edits[3] = { click_x_edit, click_y_edit, click_delay_edit };
      for (int i = 0; i < 3; i++) {
        if (!edits[i]) continue;
        SendMessageW(edits[i], WM_SETFONT, (WPARAM)A.f_body, TRUE);
        SendMessageW(edits[i], EM_SETLIMITTEXT, 12, 0);
        SetWindowTheme(edits[i], L"DarkMode_Explorer", NULL);
        SetWindowSubclass(edits[i], click_edit_proc, (UINT_PTR)(i + 1), 0);
      }
      click_fields_from_sel();
      click_layout(hwnd);
      return 0;
    }
    case WM_SIZE:
      click_layout(hwnd);
      {
        RECT rc;
        GetClientRect(hwnd, &rc);
        InvalidateRect(hwnd, &rc, FALSE);
      }
      return 0;
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT: {
      /* Double-buffer the whole modal pass; blit only the invalidated region
         so hover repaints never flash or shake the topmost dialog. */
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      RECT rc;
      GetClientRect(hwnd, &rc);
      if (rc.right > 0 && rc.bottom > 0) {
        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
        HGDIOBJ old = SelectObject(mem, bmp);
        d2_begin(mem);
        click_paint(hwnd, mem, rc);
        d2_end();
        BitBlt(dc, ps.rcPaint.left, ps.rcPaint.top,
            ps.rcPaint.right - ps.rcPaint.left,
            ps.rcPaint.bottom - ps.rcPaint.top,
            mem, ps.rcPaint.left, ps.rcPaint.top, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
      }
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_CTLCOLOREDIT: {
      HDC dc = (HDC)wp;
      SetTextColor(dc, CLR_TEXT);
      SetBkColor(dc, CLR_EDIT);
      return (LRESULT)A.b_edit;
    }
    case WM_MOUSEMOVE: {
      POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
      int hover = click_hit_test(pt);
      if (hover != hot_id) {
        RECT oldr, newr;
        if (click_hot_rect(hot_id, &oldr))
          InvalidateRect(hwnd, &oldr, FALSE);
        if (click_hot_rect(hover, &newr))
          InvalidateRect(hwnd, &newr, FALSE);
        hot_id = hover;
      }
      if (!click_tracking) {
        TRACKMOUSEEVENT tme;
        ZeroMemory(&tme, sizeof(tme));
        tme.cbSize = sizeof(tme);
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = hwnd;
        if (TrackMouseEvent(&tme)) click_tracking = TRUE;
      }
      return 0;
    }
    case WM_MOUSELEAVE:
      click_tracking = FALSE;
      if (hot_id != -1) {
        RECT oldr;
        if (click_hot_rect(hot_id, &oldr))
          InvalidateRect(hwnd, &oldr, FALSE);
        hot_id = -1;
      }
      return 0;
    case WM_SETCURSOR:
      if (LOWORD(lp) == HTCLIENT) {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hwnd, &pt);
        SetCursor(LoadCursorW(NULL,
            click_hit_test(pt) >= 0 ? IDC_HAND : IDC_ARROW));
        return TRUE;
      }
      break;
    case WM_MOUSEWHEEL: {
      int delta = GET_WHEEL_DELTA_WPARAM(wp);
      int maxs = g_click_count - CLICK_ROWS;
      if (maxs < 0) maxs = 0;
      int ns = click_scroll + (delta < 0 ? 1 : -1);
      if (ns < 0) ns = 0;
      if (ns > maxs) ns = maxs;
      if (ns != click_scroll) {
        click_scroll = ns;
        InvalidateRect(hwnd, &click_rc_list, FALSE);
      }
      return 0;
    }
    case WM_LBUTTONUP: {
      POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
      if (PtInRect(&click_rc_done, pt) || PtInRect(&click_rc_enable, pt) ||
          PtInRect(&click_rc_unit, pt) || PtInRect(&click_rc_capture, pt) ||
          PtInRect(&click_rc_when[0], pt) || PtInRect(&click_rc_when[1], pt) ||
          PtInRect(&click_rc_when[2], pt) ||
          PtInRect(&click_rc_add, pt) || PtInRect(&click_rc_apply, pt) ||
          PtInRect(&click_rc_up, pt) || PtInRect(&click_rc_down, pt) ||
          PtInRect(&click_rc_del, pt)) {
        SetFocus(hwnd);
      }
      if (PtInRect(&click_rc_done, pt)) {
        close_click_popup();
        return 0;
      }
      for (int i = 0; i < 3; i++) {
        if (PtInRect(&click_rc_when[i], pt)) {
          if (g_click_when != i) {
            g_click_when = i;
            wchar_t note[96];
            StringCchPrintfW(note, 96, L"Click steps will run: %s.",
                click_when_text(i));
            click_notice_set(note, TONE_OK);
            save_settings();
            for (int k = 0; k < 3; k++)
              InvalidateRect(hwnd, &click_rc_when[k], FALSE);
          }
          return 0;
        }
      }
      if (PtInRect(&click_rc_enable, pt)) {
        if (g_click_on) {
          g_click_on = FALSE;
          click_notice_set(L"Click steps are off.", TONE_MUTED);
        } else if (g_click_count == 0) {
          click_notice_set(L"Add at least one step before turning this on.",
              TONE_WARN);
        } else {
          g_click_on = TRUE;
          wchar_t note[96];
          StringCchPrintfW(note, 96, L"Click steps will run: %s.",
              click_when_text(g_click_when));
          click_notice_set(note, TONE_OK);
        }
        save_settings();
        refresh_click_label();
        InvalidateRect(hwnd, &click_rc_enable, FALSE);
        return 0;
      }
      if (PtInRect(&click_rc_unit, pt)) {
        click_toggle_unit();
        return 0;
      }
      if (PtInRect(&click_rc_capture, pt)) {
        if (click_capture_armed) click_stop_capture(TRUE);
        else click_arm_capture();
        return 0;
      }
      if (PtInRect(&click_rc_add, pt)) {
        if (click_commit(TRUE)) click_fields_from_sel();
        return 0;
      }
      if (PtInRect(&click_rc_apply, pt)) {
        if (click_commit(FALSE)) click_fields_from_sel();
        return 0;
      }
      if (PtInRect(&click_rc_up, pt)) {
        click_commit(FALSE);
        if (click_sel > 0 && click_sel < g_click_count) {
          ClickStep t = g_clicks[click_sel];
          g_clicks[click_sel] = g_clicks[click_sel - 1];
          g_clicks[click_sel - 1] = t;
          click_sel--;
          click_scroll_to_sel();
          click_fields_from_sel();
          save_settings();
          click_notice_set(L"Step moved up.", TONE_MUTED);
          InvalidateRect(hwnd, &click_rc_list, FALSE);
        }
        return 0;
      }
      if (PtInRect(&click_rc_down, pt)) {
        click_commit(FALSE);
        if (click_sel >= 0 && click_sel + 1 < g_click_count) {
          ClickStep t = g_clicks[click_sel];
          g_clicks[click_sel] = g_clicks[click_sel + 1];
          g_clicks[click_sel + 1] = t;
          click_sel++;
          click_scroll_to_sel();
          click_fields_from_sel();
          save_settings();
          click_notice_set(L"Step moved down.", TONE_MUTED);
          InvalidateRect(hwnd, &click_rc_list, FALSE);
        }
        return 0;
      }
      if (PtInRect(&click_rc_del, pt)) {
        if (click_sel >= 0 && click_sel < g_click_count) {
          for (int i = click_sel; i + 1 < g_click_count; i++)
            g_clicks[i] = g_clicks[i + 1];
          g_click_count--;
          if (click_sel >= g_click_count) click_sel = g_click_count - 1;
          if (g_click_count == 0) {
            g_click_on = FALSE;
            click_sel = -1;
          }
          click_scroll_to_sel();
          click_fields_from_sel();
          save_settings();
          refresh_click_label();
          click_notice_set(L"Step deleted.", TONE_MUTED);
          InvalidateRect(hwnd, &click_rc_list, FALSE);
        }
        return 0;
      }
      for (int i = 0; i < CLICK_ROWS; i++) {
        if (!PtInRect(&click_row_rc[i], pt)) continue;
        int idx = click_scroll + i;
        if (idx >= g_click_count) break;
        if (pt.x < click_row_rc[i].left + S(30)) {
          click_commit(FALSE);
          g_clicks[idx].enabled = !g_clicks[idx].enabled;
          save_settings();
          click_notice_set(g_clicks[idx].enabled
              ? L"Step enabled." : L"Step disabled.", TONE_MUTED);
          InvalidateRect(hwnd, &click_rc_list, FALSE);
        } else {
          click_commit(FALSE);
          click_sel = idx;
          click_fields_from_sel();
          InvalidateRect(hwnd, &click_rc_list, FALSE);
        }
        return 0;
      }
      return 0;
    }
    case WM_TIMER:
      if (wp == 1 && click_capture_armed) {
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
          click_stop_capture(TRUE);
          return 0;
        }
        BOOL down = (GetAsyncKeyState(VK_F8) & 0x8000) != 0;
        if (down && !click_capture_down) {
          click_do_capture();
          return 0;
        }
        click_capture_down = down;
      }
      return 0;
    case WM_KEYDOWN:
      if (wp == VK_ESCAPE) {
        if (click_capture_armed) click_stop_capture(TRUE);
        else close_click_popup();
        return 0;
      }
      if (wp == VK_RETURN) {
        if (click_commit(click_sel < 0)) click_fields_from_sel();
        return 0;
      }
      return 0;
    case WM_COMMAND:
      if (LOWORD(wp) == 1) {
        if (click_commit(click_sel < 0)) click_fields_from_sel();
        return 0;
      }
      return 0;
    case WM_ACTIVATE:
      if (click_ready && LOWORD(wp) == WA_INACTIVE) close_click_popup();
      return 0;
    case WM_CLOSE:
      close_click_popup();
      return 0;
    case WM_DESTROY:
      if (click_popup == hwnd) {
        KillTimer(hwnd, 1);
        click_popup = NULL;
        click_ready = FALSE;
        click_capture_armed = FALSE;
        click_x_edit = click_y_edit = click_delay_edit = NULL;
        modal_active = FALSE;
      }
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

static void close_click_popup(void) {
  HWND h = click_popup;
  if (!h) return;
  click_stop_capture(FALSE);
  if (click_sel >= 0 && click_sel < g_click_count) click_commit(FALSE);
  save_settings();
  refresh_click_label();
  DestroyWindow(h);
  SetFocus(A.text);
  if (g_click_on) {
    wchar_t msg[128];
    StringCchPrintfW(msg, 128, L"Click steps are on: %s.",
        click_when_text(g_click_when));
    set_status(msg, TONE_MUTED);
  } else if (g_click_count) {
    set_status(L"Click steps saved but turned off.", TONE_MUTED);
  }
}

static void open_click_popup(void) {
  if (click_popup) return;
  close_unit_popup();
  close_choice_popup();
  close_pool_popup();
  close_about_popup();
  click_ready = FALSE;
  hot_id = -1;
  click_tracking = FALSE;
  click_capture_armed = FALSE;
  click_capture_down = FALSE;
  click_scroll = 0;
  if (click_sel >= g_click_count) click_sel = g_click_count - 1;
  if (click_sel < 0 && g_click_count > 0) click_sel = 0;
  click_notice_set(L"", TONE_MUTED);

  RECT mr;
  GetWindowRect(A.hwnd, &mr);
  RECT wa;
  work_area(&wa);
  int w = S(560);
  int h = S(496);
  int x = (mr.left + mr.right - w) / 2;
  int y = (mr.top + mr.bottom - h) / 2;
  if (x + w > wa.right - S(4)) x = wa.right - S(4) - w;
  if (x < wa.left + S(4)) x = wa.left + S(4);
  if (y + h > wa.bottom - S(4)) y = wa.bottom - S(4) - h;
  if (y < wa.top + S(4)) y = wa.top + S(4);

  modal_active = TRUE;
  click_popup = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
      CLICKSEQ_CLASS, L"", WS_POPUP, x, y, w, h, A.hwnd, NULL,
      GetModuleHandleW(NULL), NULL);
  if (!click_popup) {
    modal_active = FALSE;
    return;
  }
  if (click_sel >= 0 && click_sel < g_click_count) {
    click_fields_from_sel();
  } else if (click_x_edit) {
    POINT p;
    GetCursorPos(&p);
    wchar_t b[32];
    StringCchPrintfW(b, 32, L"%d", (int)p.x);
    SetWindowTextW(click_x_edit, b);
    StringCchPrintfW(b, 32, L"%d", (int)p.y);
    SetWindowTextW(click_y_edit, b);
    SetWindowTextW(click_delay_edit, L"0");
  }
  ShowWindow(click_popup, SW_SHOW);
  SetFocus(click_popup);
  click_ready = TRUE;
  {
    RECT rc;
    GetClientRect(click_popup, &rc);
    InvalidateRect(click_popup, &rc, TRUE);
  }
}

/* ---------- actions ---------- */
static int read_int(HWND h, int fallback, int lo, int hi) {
  wchar_t buf[32];
  GetWindowTextW(h, buf, 32);
  if (!buf[0]) return fallback;
  wchar_t *end = buf;
  long long v = _wcstoi64(buf, &end, 10);
  if (end == buf) return fallback;
  if (v < lo) v = lo;
  if (v > hi) v = hi;
  return (int)v;
}

static BOOL is_our_window(HWND h) {
  return h && (GetAncestor(h, GA_ROOT) == A.hwnd ||
               GetAncestor(h, GA_ROOTOWNER) == A.hwnd);
}

static void stop_typing(void) {
  if (!A.running) return;
  A.paused = FALSE;
  A.focus_paused = FALSE;
  SetEvent(A.stop);
  set_state(L"Stopping", TONE_WARN);
  set_status(L"Stopping after the current line.", TONE_WARN);
  InvalidateRect(A.hwnd, &A.rc_editor, FALSE);
}

static void pause_typing(void) {
  if (!A.running || A.paused || !A.resume) return;
  ResetEvent(A.resume);
  A.paused = TRUE;
  session_active_commit();
  set_state(L"Paused", TONE_WARN);
  set_run_progress_status(L"Paused", TONE_WARN);
  InvalidateRect(A.hwnd, &A.rc_editor, FALSE);
  cue_event(1, L"Blurt paused", A.status);
}

static void resume_typing(void) {
  if (!A.running || !A.paused || !A.resume) return;
  SetEvent(A.resume);
  A.paused = FALSE;
  A.focus_paused = FALSE;
  session_active_begin();
  set_state(L"Running", TONE_OK);
  set_run_progress_status(L"Running", TONE_OK);
  InvalidateRect(A.hwnd, &A.rc_editor, FALSE);
}

static int count_message_lines(const wchar_t *s, int len) {
  int count = 0, i = 0;
  while (i <= len) {
    int start = i;
    while (i < len && s[i] != L'\r' && s[i] != L'\n') i++;
    BOOL blank = TRUE;
    for (int j = start; j < i; j++) {
      if (!iswspace(s[j])) { blank = FALSE; break; }
    }
    if (!blank) count++;
    if (i >= len) break;
    if (s[i] == L'\r' && i + 1 < len && s[i + 1] == L'\n') i += 2;
    else i++;
  }
  return count;
}

/* ---------- focus lock and auto-stop ---------- */
static int run_messages_done(void) {
  if (A.run_pass <= 0) return 0;
  int total = A.run_line_total > 0 ? A.run_line_total : 1;
  long long done = (long long)(A.run_pass - 1) * total;
  if (A.run_line_no > 0) done += A.run_line_no - 1;
  return done > 0x7FFFFFFF ? 0x7FFFFFFF : (int)done;
}

static void run_guard_tick(void) {
  if (!A.running) { KillTimer(A.hwnd, 4); return; }

  if (A.focus_lock && A.focus_pid && !A.paused && !A.click_active) {
    HWND fg = GetForegroundWindow();
    DWORD pid = 0;
    if (fg) GetWindowThreadProcessId(fg, &pid);
    if (!pid || pid != A.focus_pid) {
      pause_typing();
      A.focus_paused = TRUE;
      set_run_progress_status(L"Paused: focus left the target window", TONE_WARN);
    }
  }

  if (A.autostop_on && !A.autostop_hit) {
    BOOL hit = FALSE;
    int unit = clamp_i(A.autostop_unit, 0, 5);
    double limit_ms = (double)A.autostop_mins * UNIT_SECONDS[unit] * 1000.0;
    if (A.autostop_mins > 0 && limit_ms > 0.0 &&
        (double)(GetTickCount64() - A.run_start) >= limit_ms)
      hit = TRUE;
    if (A.autostop_msgs > 0 && run_messages_done() >= A.autostop_msgs)
      hit = TRUE;
    if (hit) {
      A.autostop_hit = TRUE;
      stop_typing();
    }
  }
}

static void start_typing(void) {
  if (A.running) {
    set_status(L"A run is already active.", TONE_MUTED);
    return;
  }
  HWND fg = GetForegroundWindow();
  BOOL clicks_ready = g_click_on && click_enabled_count() > 0;
  if (is_our_window(fg) && !g_tray_start && !clicks_ready) {
    set_status(L"Blurt does not type into itself. Focus another window first.", TONE_WARN);
    return;
  }
  A.focus_pid = 0;
  if (fg && !is_our_window(fg)) GetWindowThreadProcessId(fg, &A.focus_pid);
  A.focus_paused = FALSE;
  A.autostop_hit = FALSE;

  int len = GetWindowTextLengthW(A.text);
  BOOL has = FALSE;
  wchar_t *raw = len > 0 ? malloc((len + 1) * sizeof(wchar_t)) : NULL;
  if (raw) {
    GetWindowTextW(A.text, raw, len + 1);
    for (int i = 0; i < len; i++) if (!iswspace(raw[i])) { has = TRUE; break; }
  }
  if (!raw || !has) {
    free(raw);
    set_status(L"Add some text first.", TONE_WARN);
    SetFocus(A.text);
    return;
  }

  Run *run = malloc(sizeof(Run));
  if (!run) { free(raw); return; }
  run->text = raw;
  run->len = len;
  run->loops = A.inf_opt ? 0 : read_int(A.edit_loops, 1, 1, 999999);
  run->delay = delay_ms();
  run->infinite = A.inf_opt;
  run->jitter = A.jitter;
  run->paste = A.paste_mode;
  run->shift_enter = A.shift_enter;
  run->order = A.order_index;
  run->clicks_on = g_click_on;
  run->click_when = clamp_i(g_click_when, 0, 2);
  run->click_count = g_click_on ? g_click_count : 0;
  if (run->click_count > CLICK_MAX) run->click_count = CLICK_MAX;
  if (run->click_count > 0)
    memcpy(run->clicks, g_clicks, (size_t)run->click_count * sizeof(ClickStep));
  int msg_lines = count_message_lines(raw, len);
  if (msg_lines < 1) msg_lines = 1;
  run->stop = CreateEventW(NULL, TRUE, FALSE, NULL);
  run->resume = CreateEventW(NULL, TRUE, TRUE, NULL);
  if (!run->stop || !run->resume) {
    if (run->stop) CloseHandle(run->stop);
    if (run->resume) CloseHandle(run->resume);
    free(raw);
    free(run);
    set_status(L"Could not start the run.", TONE_ERROR);
    return;
  }

  A.stop = run->stop;
  A.resume = run->resume;
  A.running = TRUE;
  A.paused = FALSE;
  A.finite = !run->infinite;
  A.click_active = run->clicks_on && run->click_count > 0;
  A.typed = 0;
  InterlockedExchange64(&A.run_sent, 0);
  A.run_pass = 0;
  A.run_line_no = 0;
  A.run_line_total = msg_lines;
  A.run_loops = run->loops;
  A.run_infinite = run->infinite;
  A.active_line = 0;
  A.run_start = GetTickCount64();
  A.thread = CreateThread(NULL, 0, typing_thread, run, 0, NULL);
  if (!A.thread) {
    CloseHandle(run->stop);
    CloseHandle(run->resume);
    A.stop = NULL;
    A.resume = NULL;
    A.running = FALSE;
    free(run->text);
    free(run);
    set_status(L"Could not start the run.", TONE_ERROR);
    return;
  }

  InvalidateRect(A.hwnd, &A.rc_editor, FALSE);
  InvalidateRect(A.gutter, NULL, FALSE);

  A.progress_pos = 0;
  A.progress_marquee = run->infinite;
  InvalidateRect(A.progress, NULL, FALSE);
  if (run->infinite) SetTimer(A.hwnd, 2, 50, NULL);
  SetTimer(A.hwnd, 4, 250, NULL);
  session_active_begin();
  set_state(L"Running", TONE_OK);
  wchar_t msg[160];
  StringCchPrintfW(msg, 160, L"Typing into the focused window. %s pauses.",
      A.hot_pause_ok ? A.hot_pause_label : L"Pause");
  set_status(msg, TONE_OK);
}

static void finish_run(int passes, int status) {
  ULONGLONG elapsed = GetTickCount64() - A.run_start;
  A.running = FALSE;
  A.paused = FALSE;
  A.click_active = FALSE;
  session_active_commit();
  {
    LONG64 sent = InterlockedExchange64(&A.run_sent, 0);
    if (sent > 0) {
      if (A.session_msgs > 9223372036854775807LL - sent) A.session_msgs = 9223372036854775807LL;
      else A.session_msgs += sent;
      if (A.lifetime_sent > 9223372036854775807LL - sent) A.lifetime_sent = 9223372036854775807LL;
      else A.lifetime_sent += sent;
    }
  }
  /* Persist lifetime telemetry on run stop (counts + uptime). */
  A.lifetime_uptime_ms = lifetime_uptime_now();
  A.session_active_ms = 0;
  A.active_start = 0;
  lifetime_stats_save();
  A.active_line = 0;
  A.run_line_no = 0;
  A.focus_paused = FALSE;
  KillTimer(A.hwnd, 2);
  KillTimer(A.hwnd, 4);
  A.progress_marquee = FALSE;
  A.progress_pos = (A.finite && status == 0) ? 100 : A.progress_pos;
  InvalidateRect(A.progress, NULL, FALSE);
  InvalidateRect(A.hwnd, &A.rc_editor, FALSE);
  InvalidateRect(A.gutter, NULL, TRUE);
  invalidate_lifetime_stats();

  if (status == 1) {
    wchar_t c[32], msg[128];
    fmt_int(A.typed, c, 32);
    StringCchPrintfW(msg, 128, L"Stopped after %s characters.", c);
    set_status(msg, TONE_WARN);
    set_state(L"Idle", TONE_MUTED);
  } else if (status == 2) {
    set_status(L"Windows blocked the keystrokes. Run Blurt as admin if the target is elevated.", TONE_ERROR);
    set_state(L"Error", TONE_ERROR);
  } else {
    wchar_t chars[32], msg[160];
    fmt_int(A.typed, chars, 32);
    if (passes > 1) {
      wchar_t p[32];
      fmt_int(passes, p, 32);
      if (elapsed < 1) StringCchPrintfW(msg, 160, L"Finished %s passes instantly.", p);
      else StringCchPrintfW(msg, 160, L"Finished %s passes in %llu ms.", p, elapsed);
    } else {
      if (elapsed < 1) StringCchPrintfW(msg, 160, L"Finished %s characters instantly.", chars);
      else StringCchPrintfW(msg, 160, L"Finished %s characters in %llu ms.", chars, elapsed);
    }
    set_status(msg, TONE_OK);
    set_state(L"Idle", TONE_MUTED);
  }

  if (status == 0)
    cue_event(0, L"Blurt finished", A.status);
  else if (status == 2)
    cue_event(2, L"Blurt hit a problem", A.status);
  else if (A.autostop_hit)
    cue_event(1, L"Blurt auto-stopped", A.status);

  if (A.thread) {
    WaitForSingleObject(A.thread, 500);
    CloseHandle(A.thread);
    A.thread = NULL;
  }
  if (A.stop) {
    CloseHandle(A.stop);
    A.stop = NULL;
  }
  if (A.resume) {
    CloseHandle(A.resume);
    A.resume = NULL;
  }
  maybe_apply_update();
}

/* ---------- import / export ---------- */
static BOOL pick_txt(HWND owner, BOOL save, wchar_t *out, DWORD cch) {
  OPENFILENAMEW ofn;
  ZeroMemory(&ofn, sizeof(ofn));
  ofn.lStructSize = sizeof(ofn);
  ofn.hwndOwner = owner;
  ofn.lpstrFilter = L"Text files (*.txt)\0*.txt\0All files (*.*)\0*.*\0\0";
  ofn.lpstrFile = out;
  ofn.nMaxFile = cch;
  ofn.lpstrDefExt = L"txt";
  ofn.Flags = OFN_EXPLORER | OFN_HIDEREADONLY | OFN_LONGNAMES |
             (save ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
  return save ? GetSaveFileNameW(&ofn) : GetOpenFileNameW(&ofn);
}

static void ensure_txt_ext(wchar_t *path, DWORD cch) {
  size_t n = wcslen(path);
  if (n >= 4 && _wcsicmp(path + n - 4, L".txt") == 0) return;
  if (n + 4 < cch) StringCchCopyW(path + n, cch - (DWORD)n, L".txt");
}

/* ---------- updater ---------- */
static int version_num(const wchar_t *s) {
  unsigned long parts[3] = {0, 0, 0};
  int i = 0;
  if (*s == L'v' || *s == L'V') s++;
  while (*s && i < 3) {
    wchar_t *end;
    parts[i] = wcstoul(s, &end, 10);
    if (end == s) break;
    s = end;
    if (*s == L'.') s++;
    i++;
  }
  return (int)(parts[0] * 1000000UL + parts[1] * 1000UL + parts[2]);
}

static int version_newer(const wchar_t *tag, const wchar_t *cur) {
  return version_num(tag) > version_num(cur);
}

/* The /releases/latest redirect names the newest tag without using the API,
   so polling stays fast and never runs into an hourly rate limit. */
static wchar_t *latest_tag(void) {
  HINTERNET sess, conn, req;
  DWORD redirect = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
  DWORD status = 0, len;
  wchar_t loc[512];
  wchar_t *tag = NULL;

  sess = WinHttpOpen(L"Blurt-Updater/1.3", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
      WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
  if (!sess) return NULL;
  WinHttpSetTimeouts(sess, 5000, 5000, 5000, 15000);
  conn = WinHttpConnect(sess, L"github.com", INTERNET_DEFAULT_HTTPS_PORT, 0);
  if (!conn) { WinHttpCloseHandle(sess); return NULL; }
  req = WinHttpOpenRequest(conn, L"GET", L"/nawaf49/blurt/releases/latest",
      NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
  if (!req) { WinHttpCloseHandle(conn); WinHttpCloseHandle(sess); return NULL; }
  WinHttpSetOption(req, WINHTTP_OPTION_REDIRECT_POLICY, &redirect, sizeof(redirect));
  if (WinHttpSendRequest(req,
      L"User-Agent: Blurt\r\nAccept: text/html\r\n", (DWORD)-1,
      WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
      WinHttpReceiveResponse(req, NULL)) {
    len = sizeof(status);
    if (WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
        WINHTTP_HEADER_NAME_BY_INDEX, &status, &len, WINHTTP_NO_HEADER_INDEX) &&
        status >= 300 && status < 400) {
      len = sizeof(loc);
      if (WinHttpQueryHeaders(req, WINHTTP_QUERY_LOCATION,
          WINHTTP_HEADER_NAME_BY_INDEX, loc, &len, WINHTTP_NO_HEADER_INDEX)) {
        wchar_t *p = wcsstr(loc, L"/releases/tag/");
        if (p) {
          wchar_t *end;
          p += 14;
          tag = _wcsdup(p);
          if (tag) {
            end = wcspbrk(tag, L"?#");
            if (end) *end = 0;
            if (!tag[0]) { free(tag); tag = NULL; }
          }
        }
      }
    }
  }
  WinHttpCloseHandle(req);
  WinHttpCloseHandle(conn);
  WinHttpCloseHandle(sess);
  return tag;
}

static char *http_get(const wchar_t *host, const wchar_t *path, DWORD *out_size) {
  HINTERNET sess, conn, req;
  DWORD status = 0, status_len = sizeof(status), cap = 8192, total = 0;
  DWORD redirect = WINHTTP_OPTION_REDIRECT_POLICY_ALWAYS;
  char *buf = malloc(cap);
  *out_size = 0;
  if (!buf) return NULL;

  sess = WinHttpOpen(L"Blurt-Updater/1.2", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
      WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
  if (!sess) { free(buf); return NULL; }
  WinHttpSetTimeouts(sess, 5000, 5000, 5000, 15000);
  conn = WinHttpConnect(sess, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
  if (!conn) { WinHttpCloseHandle(sess); free(buf); return NULL; }
  req = WinHttpOpenRequest(conn, L"GET", path, NULL, WINHTTP_NO_REFERER,
      WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
  if (!req) { WinHttpCloseHandle(conn); WinHttpCloseHandle(sess); free(buf); return NULL; }
  WinHttpSetOption(req, WINHTTP_OPTION_REDIRECT_POLICY, &redirect, sizeof(redirect));
  if (!WinHttpSendRequest(req,
      L"User-Agent: Blurt\r\nAccept: */*\r\n", (DWORD)-1,
      WINHTTP_NO_REQUEST_DATA, 0, 0, 0) ||
      !WinHttpReceiveResponse(req, NULL)) {
    WinHttpCloseHandle(req); WinHttpCloseHandle(conn); WinHttpCloseHandle(sess); free(buf); return NULL;
  }
  WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
      WINHTTP_HEADER_NAME_BY_INDEX, &status, &status_len, WINHTTP_NO_HEADER_INDEX);
  if (status != 200) {
    WinHttpCloseHandle(req); WinHttpCloseHandle(conn); WinHttpCloseHandle(sess); free(buf); return NULL;
  }
  for (;;) {
    DWORD avail = 0, got = 0;
    if (!WinHttpQueryDataAvailable(req, &avail) || avail == 0) break;
    if (total + avail + 1 > cap) {
      char *bigger;
      cap = (total + avail + 1) * 2;
      bigger = realloc(buf, cap);
      if (!bigger) break;
      buf = bigger;
    }
    if (!WinHttpReadData(req, buf + total, avail, &got) || got == 0) break;
    total += got;
  }
  WinHttpCloseHandle(req);
  WinHttpCloseHandle(conn);
  WinHttpCloseHandle(sess);
  buf[total] = 0;
  *out_size = total;
  return buf;
}

static BOOL request_update_check(void) {
  if (!A.update_wake) return FALSE;
  ULONGLONG now = GetTickCount64();
  if (last_update_request && now - last_update_request < 5000) return FALSE;
  last_update_request = now;
  last_update_poll = now; /* count a manual check as fresh */
  A.update_manual = TRUE;
  SetEvent(A.update_wake);
  return TRUE;
}

/* The background updater thread can miss wakes after long sleep/lock spans on
   some systems. Nudge it from the 1s UI timer so checks keep happening even
   when Blurt has been idle for days. */
static void ensure_update_poll(void) {
  ULONGLONG now = GetTickCount64();
  DWORD due = (A.update_state == 3) ? 30000 : 10000; /* keep checking; retry slower on errors */
  if (!A.update_wake || A.update_ready) return;
  if (A.update_checking && last_update_poll && now - last_update_poll < 15000) return;
  if (last_update_poll && now - last_update_poll < due) return;
  last_update_poll = now;
  SetEvent(A.update_wake);
}

static DWORD WINAPI update_thread(LPVOID param) {
  (void)param;
  DWORD wait_ms = 0;          /* check immediately on launch */
  DWORD retry_ms = 15000;
  for (;;) {
    DWORD exe_size = 0;
    char *exe;
    wchar_t *tag, path[MAX_PATH], temp[MAX_PATH], dest[MAX_PATH];
    HANDLE f;
    HANDLE waits[2] = { A.update_stop, A.update_wake };
    DWORD wait_count = A.update_wake ? 2 : 1;
    DWORD hit = WaitForMultipleObjects(wait_count, waits, FALSE, wait_ms);
    if (hit == WAIT_OBJECT_0) break;
    /* WAIT_OBJECT_0 + 1 means the UI asked for an immediate check. */
    BOOL manual = A.update_manual;
    A.update_manual = FALSE;

    tag = latest_tag();
    if (!tag) {
      /* Back off when GitHub is unreachable or throttling us. */
      if (manual) PostMessageW(A.hwnd, WM_APP_UP2DATE, 1, 0);
      wait_ms = retry_ms;
      retry_ms = retry_ms < 120000 ? retry_ms * 2 : 120000;
      continue;
    }
    retry_ms = 15000;
    if (!version_newer(tag, APP_VERSION)) {
      free(tag);
      if (manual) PostMessageW(A.hwnd, WM_APP_UP2DATE, 0, 0);
      wait_ms = 15000;    /* light no-cache redirect check */
      continue;
    }
    StringCchPrintfW(path, MAX_PATH,
        L"/nawaf49/blurt/releases/download/%s/Blurt.exe", tag);
    free(tag);

    exe = http_get(L"github.com", path, &exe_size);
    if (!exe || exe_size < 10000 || exe[0] != 'M' || exe[1] != 'Z') {
      free(exe);
      if (manual) PostMessageW(A.hwnd, WM_APP_UP2DATE, 1, 0);
      wait_ms = 15000;
      continue;
    }
    GetTempPathW(MAX_PATH, temp);
    StringCchPrintfW(dest, MAX_PATH, L"%sBlurt-update.exe", temp);
    f = CreateFileW(dest, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f != INVALID_HANDLE_VALUE) {
      DWORD written = 0;
      WriteFile(f, exe, exe_size, &written, NULL);
      CloseHandle(f);
      if (written == exe_size) {
        wchar_t cur[MAX_PATH];
        /* Never loop: only apply when the downloaded binary is actually different. */
        if (GetModuleFileNameW(NULL, cur, MAX_PATH) && same_file_sha256(cur, dest)) {
          DeleteFileW(dest);
          free(exe);
          if (manual) PostMessageW(A.hwnd, WM_APP_UP2DATE, 0, 0);
          wait_ms = 60000;
          continue;
        }
        free(A.update_path);
        A.update_path = _wcsdup(dest);
        A.update_ready = TRUE;
        PostMessageW(A.hwnd, WM_APP_UPDATE, 0, 0);
        free(exe);
        /* Keep the download until the UI applies it, then retry later
           if it could not be installed. */
        while (A.update_ready) {
          if (WaitForSingleObject(A.update_stop, 1000) == WAIT_OBJECT_0) return 0;
        }
        wait_ms = 60000;
        continue;
      }
    }
    free(exe);
    if (manual) PostMessageW(A.hwnd, WM_APP_UP2DATE, 1, 0);
    wait_ms = 15000;
  }
  return 0;
}

static void discard_update(void) {
  if (A.update_path) DeleteFileW(A.update_path);
  free(A.update_path);
  A.update_path = NULL;
  A.update_ready = FALSE;
}

static BOOL file_sha256(const wchar_t *path, wchar_t out[65]) {
  static const wchar_t hex[] = L"0123456789abcdef";
  HCRYPTPROV prov = 0;
  HCRYPTHASH hash = 0;
  HANDLE f = INVALID_HANDLE_VALUE;
  BYTE buf[8192], digest[32];
  DWORD got = 0, dlen = 32;
  BOOL ok = FALSE;
  out[0] = 0;
  f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
      NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
  if (f == INVALID_HANDLE_VALUE) return FALSE;
  if (!CryptAcquireContextW(&prov, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT))
    goto done;
  if (!CryptCreateHash(prov, CALG_SHA_256, 0, 0, &hash))
    goto done;
  while (ReadFile(f, buf, sizeof(buf), &got, NULL) && got > 0) {
    if (!CryptHashData(hash, buf, got, 0)) goto done;
  }
  if (!CryptGetHashParam(hash, HP_HASHVAL, digest, &dlen, 0) || dlen != 32)
    goto done;
  for (DWORD i = 0; i < 32; i++) {
    out[i * 2] = hex[(digest[i] >> 4) & 0xF];
    out[i * 2 + 1] = hex[digest[i] & 0xF];
  }
  out[64] = 0;
  ok = TRUE;
done:
  if (hash) CryptDestroyHash(hash);
  if (prov) CryptReleaseContext(prov, 0);
  if (f != INVALID_HANDLE_VALUE) CloseHandle(f);
  return ok;
}

static BOOL same_file_sha256(const wchar_t *a, const wchar_t *b) {
  wchar_t ha[65], hb[65];
  if (!file_sha256(a, ha) || !file_sha256(b, hb)) return FALSE;
  return _wcsicmp(ha, hb) == 0;
}

static BOOL cleanup_update_files(void) {
  wchar_t old_path[MAX_PATH];
  if (!GetModuleFileNameW(NULL, old_path, MAX_PATH)) return TRUE;
  StringCchCatW(old_path, MAX_PATH, L".old");
  if (!DeleteFileW(old_path) && GetLastError() == ERROR_FILE_NOT_FOUND) return TRUE;
  return GetFileAttributesW(old_path) == INVALID_FILE_ATTRIBUTES;
}

/* Rename the running exe aside, put the new one in its place and start it.
   Renaming a running image is allowed on the same volume, so no helper
   process or script is needed. */
static void maybe_apply_update(void) {
  wchar_t exe_path[MAX_PATH], new_path[MAX_PATH], old_path[MAX_PATH], cmd[MAX_PATH + 4];
  wchar_t dir[MAX_PATH], *slash;
  STARTUPINFOW si;
  PROCESS_INFORMATION pi;
  HANDLE f;
  LARGE_INTEGER size;

  if (!A.update_ready || A.running || !A.update_path) return;
  if (!GetModuleFileNameW(NULL, exe_path, MAX_PATH)) return;

  /* Safety: never relaunch over an identical binary (prevents update loops). */
  if (same_file_sha256(exe_path, A.update_path)) {
    discard_update();
    A.update_state = 2;
    A.update_checking = FALSE;
    last_update_poll = GetTickCount64();
    about_invalidate();
    return;
  }

  StringCchCopyW(dir, MAX_PATH, exe_path);
  slash = wcsrchr(dir, L'\\');
  if (slash) *slash = 0;
  StringCchPrintfW(new_path, MAX_PATH, L"%s.new", exe_path);
  StringCchPrintfW(old_path, MAX_PATH, L"%s.old", exe_path);

  f = CreateFileW(A.update_path, GENERIC_READ, FILE_SHARE_READ, NULL,
      OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  if (f == INVALID_HANDLE_VALUE) { discard_update(); return; }
  if (!GetFileSizeEx(f, &size) || size.QuadPart < 10000) {
    CloseHandle(f);
    discard_update();
    return;
  }
  CloseHandle(f);

  if (!CopyFileW(A.update_path, new_path, FALSE)) {
    set_status(L"Update ready, but Blurt's folder is not writable.", TONE_WARN);
    discard_update();
    return;
  }

  DeleteFileW(old_path);
  if (!MoveFileExW(exe_path, old_path, MOVEFILE_REPLACE_EXISTING)) {
    DeleteFileW(new_path);
    set_status(L"Could not install the update. Close other copies of Blurt.", TONE_WARN);
    discard_update();
    return;
  }
  if (!MoveFileExW(new_path, exe_path, MOVEFILE_REPLACE_EXISTING)) {
    MoveFileExW(old_path, exe_path, MOVEFILE_REPLACE_EXISTING);
    DeleteFileW(new_path);
    set_status(L"Could not install the update.", TONE_WARN);
    discard_update();
    return;
  }

  discard_update();

  /* Let the new copy claim the single-instance slot before this one exits. */
  if (app_mutex) { CloseHandle(app_mutex); app_mutex = NULL; }

  ZeroMemory(&si, sizeof(si));
  si.cb = sizeof(si);
  si.dwFlags = STARTF_USESHOWWINDOW;
  si.wShowWindow = SW_SHOWNOACTIVATE;
  ZeroMemory(&pi, sizeof(pi));
  StringCchPrintfW(cmd, MAX_PATH + 4, L"\"%s\"", exe_path);
  if (CreateProcessW(exe_path, cmd, NULL, NULL, FALSE, 0, NULL,
      dir[0] ? dir : NULL, &si, &pi)) {
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    PostMessageW(A.hwnd, WM_CLOSE, 0, 0);
  } else {
    /* Relaunch failed; keep running this copy. */
    app_mutex = CreateMutexW(NULL, TRUE, L"Local\\Blurt-SingleInstance");
    set_status(L"Update installed, but restart failed. Please reopen Blurt.", TONE_WARN);
  }
}

/* ---------- hotkey capture ---------- */
static int hot_which_from_id(int id) {
  if (id == ID_HOT_START) return 1;
  if (id == ID_HOT_STOP) return 2;
  if (id == ID_HOT_PAUSE) return 3;
  return 4;
}

static const wchar_t *hot_action_name(int which) {
  if (which == 1) return L"Start";
  if (which == 2) return L"Stop";
  if (which == 3) return L"Pause";
  return L"Resume";
}

static void set_hot_label(int id, const wchar_t *text) {
  HWND btn = NULL;
  if (id == ID_HOT_START) btn = A.btn_hot_start;
  else if (id == ID_HOT_STOP) btn = A.btn_hot_stop;
  else if (id == ID_HOT_PAUSE) btn = A.btn_hot_pause;
  else if (id == ID_HOT_RESUME) btn = A.btn_hot_resume;
  if (!btn) return;
  SetWindowTextW(btn, text);
  InvalidateRect(btn, NULL, TRUE);
}

static void restore_hotkey(int which, int id) {
  (void)id;
  UINT *mods, *vk;
  BOOL *ok;
  wchar_t *label;
  HWND btn;
  if (which < 1 || which > 4) return;
  hot_fields(which, &mods, &vk, &ok, &label, &btn);
  apply_hotkey(which, *mods, *vk);
  refresh_hotkey_labels();
}

static void finish_capture(void) {
  A.capture = 0;
  refresh_hotkey_labels();
  sync_state_badge();
  SetFocus(A.text);
}

static void commit_hotkey(int id, UINT vk) {
  int which = hot_which_from_id(id);
  UINT *set_mods, *set_vk;
  BOOL *ok;
  wchar_t *label;
  HWND btn;
  hot_fields(which, &set_mods, &set_vk, &ok, &label, &btn);
  UINT old_mods = *set_mods;
  UINT old_vk = *set_vk;
  UINT mods = 0;
  wchar_t new_label[64], msg[160], old_label[64];

  UnregisterHotKey(A.hwnd, which);

  if (GetAsyncKeyState(VK_CONTROL) & 0x8000) mods |= MOD_CONTROL;
  if (GetAsyncKeyState(VK_SHIFT) & 0x8000) mods |= MOD_SHIFT;
  if (GetAsyncKeyState(VK_MENU) & 0x8000) mods |= MOD_ALT;

  if (vk == VK_CONTROL || vk == VK_SHIFT || vk == VK_MENU ||
      vk == VK_LWIN || vk == VK_RWIN) {
    restore_hotkey(which, id);
    finish_capture();
    return;
  }

  BOOL standalone = (vk >= VK_F1 && vk <= VK_F24) || vk == VK_INSERT || vk == VK_DELETE ||
                    vk == VK_HOME || vk == VK_END || vk == VK_PRIOR || vk == VK_NEXT ||
                    vk == VK_UP || vk == VK_DOWN || vk == VK_LEFT || vk == VK_RIGHT;
  if (!mods && !standalone) {
    restore_hotkey(which, id);
    set_status(L"Use Ctrl, Shift or Alt with that key.", TONE_WARN);
    finish_capture();
    return;
  }
  for (int other = 1; other <= 4; other++) {
    if (other == which) continue;
    UINT *om, *ov;
    BOOL *ook;
    wchar_t *ol;
    HWND ob;
    hot_fields(other, &om, &ov, &ook, &ol, &ob);
    if (*om == mods && *ov == vk) {
      restore_hotkey(which, id);
      StringCchPrintfW(msg, 160, L"That key is already used for %s.",
          hot_action_name(other));
      set_status(msg, TONE_WARN);
      finish_capture();
      return;
    }
  }
  if (!RegisterHotKey(A.hwnd, which, mods | MOD_NOREPEAT, vk)) {
    restore_hotkey(which, id);
    set_status(L"Windows would not register that hotkey.", TONE_WARN);
    finish_capture();
    return;
  }

  *set_mods = mods;
  *set_vk = vk;
  *ok = TRUE;
  key_name(mods, vk, new_label, 64);
  key_name(old_mods, old_vk, old_label, 64);
  StringCchCopyW(label, 64, new_label);
  refresh_hotkey_labels();
  StringCchPrintfW(msg, 160, L"%s changed from %s to %s.",
      hot_action_name(which), old_label, new_label);
  set_status(msg, TONE_OK);
  InvalidateRect(A.hwnd, &A.rc_header, FALSE);
  finish_capture();
}

/* ---------- window ---------- */
static LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  switch (msg) {
    case WM_CREATE: {
      A.hwnd = hwnd;
      A.dpi = GetDpiForWindow(hwnd);
      if (!A.dpi) A.dpi = 96;
      A.base_dpi = A.dpi;
      A.nav_dir = -1;
      A.hot_start_vk = VK_F8;
      A.hot_stop_vk = VK_F9;
      A.hot_pause_vk = VK_F10;
      A.hot_resume_vk = VK_F11;
      A.hot_start_mods = A.hot_stop_mods = 0;
      A.hot_pause_mods = A.hot_resume_mods = 0;
      A.state_tone = TONE_MUTED;
      StringCchCopyW(A.state, 48, L"Idle");

      init_brushes();
      init_fonts();
      /* Creating the auto-stop edits sends EN_CHANGE, which would save the
         still-empty state over settings.ini before they are loaded. */
      A.syncing_stop = TRUE;
      create_controls(hwnd);
      load_settings();
      lifetime_stats_load();

      BOOL dark = TRUE;
      DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
      DwmSetWindowAttribute(hwnd, 19, &dark, sizeof(dark));
      int corner = 2;
      DwmSetWindowAttribute(hwnd, 33, &corner, sizeof(corner));

      layout();
      if (!A.hot_start_ok || !A.hot_stop_ok ||
          !A.hot_pause_ok || !A.hot_resume_ok)
        hotkey_report();

      SetTimer(hwnd, 1, 1000, NULL);
      A.update_stop = CreateEventW(NULL, TRUE, FALSE, NULL);
      A.update_wake = CreateEventW(NULL, FALSE, FALSE, NULL);
      A.update_thread = CreateThread(NULL, 0, update_thread, NULL, 0, NULL);
      SetFocus(A.text);
      break;
    }
    case WM_SHOWWINDOW:
      break;
    case WM_SIZE:
      if (A.dpi) layout();
      break;
    case WM_GETMINMAXINFO: {
      MINMAXINFO *mmi = (MINMAXINFO *)lParam;
      RECT wa;
      work_area(&wa);
      RECT minr = { 0, 0, S(720), S(520) };
      AdjustWindowRectEx(&minr, (DWORD)GetWindowLongW(hwnd, GWL_STYLE), FALSE,
          (DWORD)GetWindowLongW(hwnd, GWL_EXSTYLE));
      mmi->ptMinTrackSize.x = clamp_i(minr.right - minr.left, 320,
          wa.right - wa.left);
      mmi->ptMinTrackSize.y = clamp_i(minr.bottom - minr.top, 240,
          wa.bottom - wa.top);
      break;
    }
    case WM_DPICHANGED: {
      A.dpi = HIWORD(wParam);
      rebuild_fonts();
      RECT *r = (RECT *)lParam;
      SetWindowPos(hwnd, NULL, r->left, r->top, r->right - r->left,
          r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
      clamp_window_to_work_area(hwnd);
      layout();
      InvalidateRect(hwnd, NULL, TRUE);
      break;
    }
    case WM_ERASEBKGND:
      return 1;
    case WM_PRINTCLIENT: {
      HDC pdc = (HDC)wParam;
      RECT prc;
      GetClientRect(hwnd, &prc);
      d2_begin(pdc);
      paint(pdc, prc);
      d2_end();
      return 0;
    }
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      RECT rc;
      GetClientRect(hwnd, &rc);
      if (rc.right > 0 && rc.bottom > 0) {
        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
        HGDIOBJ old = SelectObject(mem, bmp);
        d2_begin(mem);
        paint(mem, rc);
        d2_end();
        BitBlt(dc, ps.rcPaint.left, ps.rcPaint.top,
            ps.rcPaint.right - ps.rcPaint.left, ps.rcPaint.bottom - ps.rcPaint.top,
            mem, ps.rcPaint.left, ps.rcPaint.top, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
      }
      EndPaint(hwnd, &ps);
      break;
    }
    case WM_CTLCOLORBTN: {
      HDC dc = (HDC)wParam;
      SetBkMode(dc, TRANSPARENT);
      SetBkColor(dc, CLR_PANEL);
      return (LRESULT)A.b_panel;
    }
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORSTATIC: {
      HDC dc = (HDC)wParam;
      HWND ctl = (HWND)lParam;
      BOOL enabled = IsWindowEnabled(ctl);
      BOOL editor = ctl == A.text || ctl == A.find_edit;
      BOOL numeric = ctl == A.edit_loops || ctl == A.edit_seconds ||
          ctl == A.edit_stop_mins || ctl == A.edit_stop_msgs;
      BOOL input = editor || numeric;
      /* Keep all inputs readable; numeric inputs must always match Loops/Delay.
         Editor/gutter use the same panel surface as the card interiors. */
      SetTextColor(dc, (numeric || enabled) ? CLR_TEXT : CLR_FAINT);
      if (ctl == A.text) { SetBkColor(dc, CLR_PANEL); return (LRESULT)A.b_panel; }
      if (ctl == A.find_edit) { SetBkColor(dc, CLR_PANEL2); return (LRESULT)A.b_panel2; }
      if (ctl == A.gutter) { SetBkColor(dc, CLR_PANEL); return (LRESULT)A.b_panel; }
      SetBkColor(dc, numeric ? CLR_EDIT : CLR_BG);
      return (LRESULT)(numeric ? A.b_edit : A.b_bg);
    }
    case WM_DRAWITEM: {
      LPDRAWITEMSTRUCT di = (LPDRAWITEMSTRUCT)lParam;
      d2_begin(di->hDC);
      draw_item(di);
      d2_end();
      return TRUE;
    }
    case WM_COMMAND: {
      int id = LOWORD(wParam);
      int code = HIWORD(wParam);
      if (id == ID_TEXT && code == EN_CHANGE) {
        int old_entries = A.gutter_entries;
        int old_active = A.gutter_active;
        int old_bucket = gutter_digit_bucket(A.gutter_entries);
        /* Counters only. No SetWindowPos/MoveWindow, no parent or EDIT
           InvalidateRect, and no EM_SCROLLCARET: the EDIT control owns its own
           rendering, so repositioning or erasing it here makes the text shake. */
        compute_counts();
        history_schedule();
        if (gutter_digit_bucket(A.gutter_entries) != old_bucket ||
            A.gutter_entries != old_entries || A.gutter_active != old_active) {
          if (A.gutter) InvalidateRect(A.gutter, NULL, FALSE);
        }
        /* Live counters: refresh only the stats readout, and only when its
           formatted string actually changed. This also syncs empty manual
           deletion (0/0/0) with no parent/card/dropdown layout shake and no
           full-bar redraw (the bar itself is double-buffered). */
        {
          wchar_t cur[80];
          format_pool_stats(cur, 80);
          if (A.btn_pool && wcscmp(A.pool_cache_stats, cur) != 0) {
            RECT pr;
            GetClientRect(A.btn_pool, &pr);
            RECT sr = { pr.right - S(240), 0, pr.right, pr.bottom };
            InvalidateRect(A.btn_pool, &sr, FALSE);
          }
        }
        pool_touch();
        break;
      }
      if (id == ID_TEXT && code == EN_VSCROLL) {
        /* Scrolling cannot change line count, so only the gutter needs repaint. */
        if (A.gutter) InvalidateRect(A.gutter, NULL, FALSE);
        break;
      }
      if (id == ID_LOOPS && code == EN_CHANGE) {
        wchar_t buf[16];
        if (A.syncing_loops) break;
        GetWindowTextW(A.edit_loops, buf, 16);
        if (!buf[0]) {
          set_status(L"Enter a loop count.", TONE_WARN);
          break;
        }
        long long v = _wcstoi64(buf, NULL, 10);
        set_infinite(v == 0, v == 0);
        sync_loops_status();
        break;
      }
      if (id == ID_LOOPS && code == EN_KILLFOCUS) {
        wchar_t buf[16];
        GetWindowTextW(A.edit_loops, buf, 16);
        if (!buf[0]) {
          A.syncing_loops = TRUE;
          SetWindowTextW(A.edit_loops, A.inf_opt ? L"0" : L"1");
          A.syncing_loops = FALSE;
        } else if (!A.inf_opt) {
          int v = read_int(A.edit_loops, 1, 1, 999999);
          wchar_t norm[16];
          StringCchPrintfW(norm, 16, L"%d", v);
          if (wcscmp(buf, norm) != 0) {
            A.syncing_loops = TRUE;
            SetWindowTextW(A.edit_loops, norm);
            A.syncing_loops = FALSE;
          }
        }
        sync_loops_status();
        break;
      }
      if ((id == ID_OPT_MINUTES || id == ID_OPT_MESSAGES) &&
          code == EN_CHANGE) {
        if (!A.syncing_stop) options_commit();
        break;
      }
      if ((id == ID_OPT_MINUTES || id == ID_OPT_MESSAGES) &&
          code == EN_KILLFOCUS) {
        wchar_t buf[16];
        options_commit();
        StringCchPrintfW(buf, 16, L"%d",
            id == ID_OPT_MINUTES ? A.autostop_mins : A.autostop_msgs);
        A.syncing_stop = TRUE;
        SetWindowTextW(id == ID_OPT_MINUTES ? A.edit_stop_mins
                                           : A.edit_stop_msgs, buf);
        A.syncing_stop = FALSE;
        break;
      }
      if (code != BN_CLICKED) break;
      switch (id) {
        case ID_INF: {
          set_infinite(!A.inf_opt, TRUE);
          sync_loops_status();
          break;
        }
        case ID_JITTER:
          A.jitter = !A.jitter;
          refresh_run_options();
          save_settings();
          set_status(A.jitter
              ? L"Jitter on: each pass waits a random time up to Delay."
              : L"Jitter off: every pass waits the exact Delay.", TONE_MUTED);
          break;
        case ID_SHIFT_ENTER:
          A.shift_enter = !A.shift_enter;
          refresh_run_options();
          save_settings();
          set_status(A.shift_enter
              ? L"Each line now ends with Shift+Enter."
              : L"Each line now ends with Enter.", TONE_MUTED);
          break;
        case ID_FOCUS:
          A.focus_lock = !A.focus_lock;
          refresh_run_options();
          save_settings();
          set_status(A.focus_lock
              ? L"Focus Lock is on: runs pause if focus leaves the target window."
              : L"Focus Lock is off.", TONE_MUTED);
          break;
        case ID_CLICKS:
          if (click_popup) close_click_popup();
          else open_click_popup();
          break;
        case ID_OPT_TRAY:
          A.tray = !A.tray;
          tray_sync();
          refresh_run_options();
          save_settings();
          break;
        case ID_OPT_STARTUP: {
          BOOL want = !A.autostart;
          if (autostart_apply(want)) {
            A.autostart = want;
            CheckDlgButton(hwnd, ID_OPT_STARTUP, A.autostart ? BST_CHECKED : BST_UNCHECKED);
          } else {
            CheckDlgButton(hwnd, ID_OPT_STARTUP, A.autostart ? BST_CHECKED : BST_UNCHECKED);
          }
          refresh_run_options();
          save_settings();
          break;
        }
        case ID_OPT_AUTOSTOP:
          A.autostop_on = !A.autostop_on;
          refresh_run_options();
          save_settings();
          set_status(A.autostop_on
              ? L"Auto-stop is on. Zero means that limit is ignored."
              : L"Auto-stop is off.", TONE_MUTED);
          break;
        case ID_FIND_PREV:
          find_do(-1);
          break;
        case ID_FIND_NEXT:
          find_do(1);
          break;
        case ID_FIND_CLOSE:
          find_close_bar();
          break;
        case ID_ORDER:
          open_choice_popup(1, A.btn_order);
          break;
        case ID_TYPING:
          open_choice_popup(2, A.btn_typing);
          break;
        case ID_UNIT:
          open_unit_popup(0);
          break;
        case ID_STOP_UNIT:
          open_unit_popup(1);
          break;
        case ID_POOL:
          open_pool_popup();
          break;
        case ID_HOT_START:
        case ID_HOT_STOP:
        case ID_HOT_PAUSE:
        case ID_HOT_RESUME: {
          A.capture = id;
          SetFocus(hwnd);
          set_hot_label(id, L"Press a key...");
          sync_state_badge();
          set_status(L"Press the new key combination, or Esc to cancel.", TONE_BUSY);
          break;
        }
        case ID_PASTE: {
          wchar_t *text = clip_get();
          if (text) {
            wchar_t *old = window_text(A.text);
            history_capture();
            if (old) { snapshot_write(L"paste", old); free(old); }
            SetWindowTextW(A.text, text);
            wchar_t msg[96];
            StringCchPrintfW(msg, 96, L"Pasted %d characters.", (int)wcslen(text));
            set_status(msg, TONE_MUTED);
            free(text);
            SetFocus(A.text);
          } else {
            set_status(L"Clipboard is empty.", TONE_WARN);
          }
          break;
        }
        case ID_COPY: {
          wchar_t *text = window_text(A.text);
          if (text) {
            clip_set(text);
            set_status(L"Copied to clipboard.", TONE_MUTED);
            free(text);
          }
          break;
        }
        case ID_CLEAR:
          {
            wchar_t *cur = window_text(A.text);
            BOOL is_default = cur && wcscmp(cur, DEFAULT_POOL_TEXT) == 0;
            free(cur);
            if (is_default) {
              set_status(L"Message Pool already has the default text.", TONE_MUTED);
              SetFocus(A.text);
              break;
            }
          }
          if (confirm_clear(hwnd)) {
            wchar_t *old = window_text(A.text);
            history_capture();
            if (old) { snapshot_write(L"clear", old); free(old); }
            SetWindowTextW(A.text, DEFAULT_POOL_TEXT);
            SendMessageW(A.text, EM_SETSEL, (WPARAM)-1, (LPARAM)-1);
            set_status(L"Message Pool cleared. Default text restored. Ctrl+Z restores it.", TONE_MUTED);
          } else {
            set_status(L"Clear cancelled.", TONE_MUTED);
          }
          SetFocus(A.text);
          break;
        case ID_EXPORT: {
          wchar_t path[MAX_PATH] = {0};
          if (!pick_txt(hwnd, TRUE, path, MAX_PATH)) break;
          ensure_txt_ext(path, MAX_PATH);
          wchar_t *text = window_text(A.text);
          if (text) {
            file_write_utf8(path, text);
            free(text);
            set_status(L"Text saved to a .txt file.", TONE_OK);
          }
          break;
        }
        case ID_IMPORT: {
          wchar_t path[MAX_PATH] = {0};
          if (!pick_txt(hwnd, FALSE, path, MAX_PATH)) break;
          wchar_t *text = file_read_utf8(path);
          if (text) {
            wchar_t *old = window_text(A.text);
            history_capture();
            if (old) { snapshot_write(L"import", old); free(old); }
            SetWindowTextW(A.text, text);
            free(text);
            set_status(L"Text loaded from a .txt file. Ctrl+Z undoes it.", TONE_OK);
            SetFocus(A.text);
          } else {
            set_status(L"Could not read that file.", TONE_ERROR);
          }
          break;
        }
      }
      break;
    }
    case WM_KEYDOWN: {
      if (!A.capture) break;
      UINT vk = (UINT)wParam;
      if (vk == VK_ESCAPE) {
        int id = A.capture;
        restore_hotkey(hot_which_from_id(id), id);
        set_status(L"Hotkey change cancelled.", TONE_MUTED);
        finish_capture();
        return 0;
      }
      if (vk == VK_SHIFT || vk == VK_CONTROL || vk == VK_MENU) return 0;
      commit_hotkey(A.capture, vk);
      return 0;
    }
    case WM_MOUSEMOVE:
    case WM_MOUSELEAVE:
      break;
    case WM_CAPTURECHANGED:
      nav_stop();
      break;
    case WM_KILLFOCUS:
      nav_stop();
      break;
    case WM_SETCURSOR: {
      POINT pt;
      GetCursorPos(&pt);
      ScreenToClient(hwnd, &pt);
      if (PtInRect(&A.rc_version, pt)) {
        SetCursor(LoadCursorW(NULL, IDC_HAND));
        return TRUE;
      }
      break;
    }
    case WM_LBUTTONUP: {
      nav_stop();
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      if (PtInRect(&A.rc_version, pt))
        toggle_about_popup();
      break;
    }
    case WM_SETFOCUS:
      if (!A.running && !A.capture && !focus_to_unit) SetFocus(A.text);
      break;
    case WM_HOTKEY:
      if (modal_active || A.capture) break;
      if (wParam == 1) start_typing();
      else if (wParam == 2) stop_typing();
      else if (wParam == 3) pause_typing();
      else if (wParam == 4) resume_typing();
      break;
    case WM_APP_PROGRESS:
      A.typed = (int)lParam;
      if (A.finite) {
        A.progress_pos = clamp_i((int)wParam, 0, 100);
        InvalidateRect(A.progress, NULL, FALSE);
      }
      /* Lifetime sent count changes during runs; update only the stats label. */
      invalidate_lifetime_stats();
      break;
    case WM_APP_RUNINFO: {
      A.run_pass = (int)wParam;
      A.run_line_no = (int)(lParam & 0xFFFF);
      int src = (int)((lParam >> 16) & 0xFFFF);
      if (src > 0) {
        A.active_line = src;
        InvalidateRect(A.gutter, NULL, FALSE);
      }
      InvalidateRect(A.hwnd, &A.rc_header, FALSE);
      set_run_progress_status(A.paused ? L"Paused" : L"Running",
          A.paused ? TONE_WARN : TONE_OK);
      break;
    }
    case WM_APP_CLICKSTATUS: {
      wchar_t *text = (wchar_t *)lParam;
      if (text) {
        if (A.running) set_status(text, TONE_BUSY);
        free(text);
      }
      break;
    }
    case WM_APP_CLICKS_START:
      A.click_active = TRUE;
      break;
    case WM_APP_CLICKS_DONE:
      A.click_active = FALSE;
      if (A.running && A.focus_lock) {
        HWND fg = GetForegroundWindow();
        DWORD pid = 0;
        if (fg && !is_our_window(fg)) GetWindowThreadProcessId(fg, &pid);
        if (pid) A.focus_pid = pid;
        A.focus_paused = FALSE;
      }
      break;
    case WM_APP_ERROR: {
      wchar_t *text = (wchar_t *)lParam;
      if (text) {
        set_status(text, TONE_ERROR);
        set_state(L"Error", TONE_ERROR);
        free(text);
      }
      break;
    }
    case WM_APP_DONE:
      finish_run((int)wParam, (int)lParam);
      break;
    case WM_APP_UPDATE:
      A.update_checking = FALSE;
      A.update_state = 4;
      last_update_poll = GetTickCount64();
      about_invalidate();
      if (!A.running) maybe_apply_update();
      break;
    case WM_APP_UP2DATE:
      A.update_checking = FALSE;
      A.update_state = wParam ? 3 : 2;
      last_update_poll = GetTickCount64();
      about_invalidate();
      set_status(wParam ? L"Could not check for updates." : L"Blurt is up to date.",
          wParam ? TONE_WARN : TONE_MUTED);
      break;
    case WM_TIMER:
      if (wParam == 1) {
        maybe_apply_update();
        ensure_update_poll();
        if (pool_dirty) pools_save();
        if (cleanup_ticks > 0) {
          if (cleanup_update_files()) cleanup_ticks = 0;
          else cleanup_ticks--;
        }
        /* Lifetime uptime advances in minute buckets while typing is active. */
        invalidate_lifetime_stats();
      } else if (wParam == 2 && A.progress_marquee) {
        InvalidateRect(A.progress, NULL, FALSE);
      } else if (wParam == 3) {
        KillTimer(hwnd, 3);
      } else if (wParam == 5) {
        KillTimer(hwnd, 5);
        history_capture();
      } else if (wParam == 4) {
        run_guard_tick();
      } else if (wParam == 6) {
        nav_tick();
      }
      break;
    case WM_APP_TRAY:
      if (lParam == WM_LBUTTONUP || lParam == WM_LBUTTONDBLCLK ||
          lParam == NIN_BALLOONUSERCLICK) {
        tray_show_window();
      } else if (lParam == WM_RBUTTONUP || lParam == WM_CONTEXTMENU) {
        tray_menu();
      }
      break;
    case WM_SYSCOMMAND:
      if ((wParam & 0xFFF0) == SC_MINIMIZE && A.tray && !A.quitting) {
        ShowWindow(hwnd, SW_HIDE);
        tray_balloon(L"Blurt is still running",
            L"Use the tray icon to show Blurt again.", 0);
        return 0;
      }
      return DefWindowProcW(hwnd, msg, wParam, lParam);
    case WM_CLOSE:
      if (A.tray && !A.quitting) {
        save_settings();
        pools_save();
        ShowWindow(hwnd, SW_HIDE);
        tray_balloon(L"Blurt is still running",
            L"Blurt keeps its hotkeys active. Right-click the tray icon to quit.", 0);
        break;
      }
      KillTimer(hwnd, 1);
      KillTimer(hwnd, 2);
      KillTimer(hwnd, 3);
      KillTimer(hwnd, 4);
      KillTimer(hwnd, 5);
      KillTimer(hwnd, 6);
      nav_stop();
      close_unit_popup();
      close_pool_popup();
      close_choice_popup();
      close_about_popup();
      if (A.tray_added) {
        NOTIFYICONDATAW nid;
        ZeroMemory(&nid, sizeof(nid));
        nid.cbSize = sizeof(nid);
        nid.hWnd = hwnd;
        nid.uID = g_tray_id;
        Shell_NotifyIconW(NIM_DELETE, &nid);
        A.tray_added = FALSE;
      }
      if (A.update_stop) SetEvent(A.update_stop);
      if (A.running) {
        SetEvent(A.stop);
        if (A.thread) WaitForSingleObject(A.thread, 1000);
      }
      /* Flush lifetime telemetry (run may have been stopped/finished already). */
      session_active_commit();
      {
        LONG64 sent = InterlockedExchange64(&A.run_sent, 0);
        if (sent > 0) {
          if (A.session_msgs > 9223372036854775807LL - sent) A.session_msgs = 9223372036854775807LL;
          else A.session_msgs += sent;
          if (A.lifetime_sent > 9223372036854775807LL - sent) A.lifetime_sent = 9223372036854775807LL;
          else A.lifetime_sent += sent;
        }
      }
      A.lifetime_uptime_ms = lifetime_uptime_now();
      A.session_active_ms = 0;
      A.active_start = 0;
      lifetime_stats_save();
      save_settings();
      pools_save();
      UnregisterHotKey(hwnd, 1);
      UnregisterHotKey(hwnd, 2);
      UnregisterHotKey(hwnd, 3);
      UnregisterHotKey(hwnd, 4);
      DestroyWindow(hwnd);
      break;
    case WM_DESTROY: {
      if (A.thread) CloseHandle(A.thread);
      if (A.stop) CloseHandle(A.stop);
      if (A.resume) CloseHandle(A.resume);
      if (A.update_thread) CloseHandle(A.update_thread);
      if (A.update_stop) CloseHandle(A.update_stop);
      if (A.update_wake) CloseHandle(A.update_wake);
      history_free_all(A.hist, &A.hist_n);
      history_free_all(A.redo, &A.redo_n);
      free(A.update_path);
      for (int i = 0; i < g_pool_count; i++) {
        free(g_pools[i].name);
        free(g_pools[i].text);
      }
      free(g_pools);
      g_pools = NULL;
      if (A.gutter_cache) { DeleteObject(A.gutter_cache); A.gutter_cache = NULL; }
      if (A.pool_cache) { DeleteObject(A.pool_cache); A.pool_cache = NULL; }
      HBRUSH brushes[] = { A.b_bg, A.b_panel, A.b_panel2, A.b_edit, A.b_accent,
                           A.b_accent_soft, A.b_accent_press, A.b_danger_bg,
                           A.b_chip, A.b_ok_soft, A.b_warn_soft, A.b_busy_soft };
      for (int i = 0; i < 12; i++) DeleteObject(brushes[i]);
      HFONT fonts[] = { A.f_title, A.f_sub, A.f_body, A.f_chip };
      for (int i = 0; i < 4; i++) DeleteObject(fonts[i]);
      PostQuitMessage(0);
      break;
    }
    default:
      return DefWindowProcW(hwnd, msg, wParam, lParam);
  }
  return 0;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, PWSTR cmd, int show) {
  (void)prev;
  (void)cmd;
  SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
  INITCOMMONCONTROLSEX icc;
  icc.dwSize = sizeof(icc);
  icc.dwICC = ICC_PROGRESS_CLASS | ICC_STANDARD_CLASSES;
  InitCommonControlsEx(&icc);

  A.dpi = 96;
  A.base_dpi = 96;
  d2_startup();

  app_mutex = CreateMutexW(NULL, TRUE, L"Local\\Blurt-SingleInstance");
  if (app_mutex && GetLastError() == ERROR_ALREADY_EXISTS) {
    HWND old = FindWindowW(CLASS_NAME, NULL);
    if (old) {
      ShowWindow(old, SW_RESTORE);
      SetForegroundWindow(old);
    }
    CloseHandle(app_mutex);
    return 0;
  }
  if (!cleanup_update_files()) cleanup_ticks = 5;

  HRESULT hrco = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

  WNDCLASSEXW popup;
  ZeroMemory(&popup, sizeof(popup));
  popup.cbSize = sizeof(popup);
  popup.lpfnWndProc = unit_popup_proc;
  popup.hInstance = inst;
  popup.hCursor = LoadCursorW(NULL, IDC_ARROW);
  popup.lpszClassName = L"BlurtUnitPopup";
  RegisterClassExW(&popup);

  WNDCLASSEXW confirm;
  ZeroMemory(&confirm, sizeof(confirm));
  confirm.cbSize = sizeof(confirm);
  confirm.style = CS_DROPSHADOW;
  confirm.lpfnWndProc = confirm_proc;
  confirm.hInstance = inst;
  confirm.hCursor = LoadCursorW(NULL, IDC_ARROW);
  confirm.lpszClassName = CONFIRM_CLASS;
  RegisterClassExW(&confirm);

  WNDCLASSEXW pool_pop;
  ZeroMemory(&pool_pop, sizeof(pool_pop));
  pool_pop.cbSize = sizeof(pool_pop);
  pool_pop.style = CS_DROPSHADOW;
  pool_pop.lpfnWndProc = pool_popup_proc;
  pool_pop.hInstance = inst;
  pool_pop.hCursor = LoadCursorW(NULL, IDC_ARROW);
  pool_pop.lpszClassName = POOL_POPUP_CLASS;
  RegisterClassExW(&pool_pop);

  WNDCLASSEXW pool_name;
  ZeroMemory(&pool_name, sizeof(pool_name));
  pool_name.cbSize = sizeof(pool_name);
  pool_name.style = CS_DROPSHADOW;
  pool_name.lpfnWndProc = pool_name_proc;
  pool_name.hInstance = inst;
  pool_name.hCursor = LoadCursorW(NULL, IDC_ARROW);
  pool_name.lpszClassName = POOL_NAME_CLASS;
  RegisterClassExW(&pool_name);

  WNDCLASSEXW choice;
  ZeroMemory(&choice, sizeof(choice));
  choice.cbSize = sizeof(choice);
  choice.style = CS_DROPSHADOW;
  choice.lpfnWndProc = choice_popup_proc;
  choice.hInstance = inst;
  choice.hCursor = LoadCursorW(NULL, IDC_ARROW);
  choice.lpszClassName = CHOICE_POPUP_CLASS;
  RegisterClassExW(&choice);

  WNDCLASSEXW about;
  ZeroMemory(&about, sizeof(about));
  about.cbSize = sizeof(about);
  about.style = CS_DROPSHADOW;
  about.lpfnWndProc = about_proc;
  about.hInstance = inst;
  about.hCursor = LoadCursorW(NULL, IDC_ARROW);
  about.lpszClassName = ABOUT_CLASS;
  RegisterClassExW(&about);

  WNDCLASSEXW clickseq;
  ZeroMemory(&clickseq, sizeof(clickseq));
  clickseq.cbSize = sizeof(clickseq);
  clickseq.style = CS_DROPSHADOW;
  clickseq.lpfnWndProc = click_proc;
  clickseq.hInstance = inst;
  clickseq.hCursor = LoadCursorW(NULL, IDC_ARROW);
  clickseq.lpszClassName = CLICKSEQ_CLASS;
  RegisterClassExW(&clickseq);


  WNDCLASSEXW wc;
  ZeroMemory(&wc, sizeof(wc));
  wc.cbSize = sizeof(wc);
  wc.style = CS_HREDRAW | CS_VREDRAW;
  wc.lpfnWndProc = wnd_proc;
  wc.hInstance = inst;
  wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));
  wc.hIconSm = wc.hIcon;
  wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
  wc.lpszClassName = CLASS_NAME;
  RegisterClassExW(&wc);

  HWND hwnd = CreateWindowExW(0, CLASS_NAME, APP_NAME,
      WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
      CW_USEDEFAULT, CW_USEDEFAULT, 820, 700, NULL, NULL, inst, NULL);
  if (!hwnd) {
    if (SUCCEEDED(hrco)) CoUninitialize();
    d2_shutdown();
    return 1;
  }

  ShowWindow(hwnd, show);
  UpdateWindow(hwnd);
  /* Enforced shell integration: keep the desktop and Start Menu shortcuts
     present and pointed at this executable. */
  ensure_integrations();

  MSG msg;
  while (GetMessageW(&msg, NULL, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  if (SUCCEEDED(hrco)) CoUninitialize();
  d2_shutdown();
  return (int)msg.wParam;
}
