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
#include <strsafe.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <wctype.h>
#include <string.h>

#define APP_NAME       L"Blurt"
#define APP_VERSION    L"v1.3.15"
#define CLASS_NAME     L"BlurtWindow"
#define CONFIRM_CLASS  L"BlurtConfirm"
#define WM_APP_PROGRESS (WM_APP + 1)
#define WM_APP_DONE     (WM_APP + 2)
#define WM_APP_ERROR    (WM_APP + 3)
#define WM_APP_UPDATE   (WM_APP + 4)

enum {
  ID_TEXT = 100, ID_PASTE, ID_COPY, ID_CLEAR, ID_LOOPS, ID_SECONDS,
  ID_INF, ID_EXPORT, ID_IMPORT, ID_PROGRESS, ID_UNIT, ID_GUTTER,
  ID_HOT_START, ID_HOT_STOP
};
enum { TONE_MUTED, TONE_OK, TONE_WARN, TONE_ERROR, TONE_BUSY };

static const COLORREF CLR_BG      = RGB(18, 20, 24);
static const COLORREF CLR_PANEL   = RGB(30, 34, 41);
static const COLORREF CLR_PANEL2  = RGB(38, 43, 52);
static const COLORREF CLR_EDIT    = RGB(24, 27, 33);
static const COLORREF CLR_BORDER  = RGB(72, 81, 95);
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
static const COLORREF CLR_DANGER_BG = RGB(45, 29, 33);
static const COLORREF CLR_OK      = RGB(83, 197, 145);
static const COLORREF CLR_WARN    = RGB(222, 177, 96);

static const wchar_t *UNIT_NAMES[6] = {
  L"Seconds", L"Minutes", L"Hours", L"Days", L"Months", L"Years"
};
static const double UNIT_SECONDS[6] = {
  1.0, 60.0, 3600.0, 86400.0, 2592000.0, 31536000.0
};

typedef struct {
  HWND hwnd, text, gutter, edit_loops, edit_seconds, chk_inf;
  HWND btn_paste, btn_copy, btn_clear, btn_export, btn_import;
  HWND btn_hot_start, btn_hot_stop, unit, unit_popup, progress, tooltip;
  HFONT f_title, f_sub, f_body, f_chip, f_button, f_mono;
  HBRUSH b_bg, b_panel, b_panel2, b_edit, b_accent, b_accent_soft,
      b_accent_press, b_danger_bg, b_chip;
  RECT rc_text, rc_gutter, rc_editor, rc_toolbar, rc_count, rc_card, rc_msg, rc_hot;
  RECT rc_loops, rc_seconds, rc_unit, rc_hot_start, rc_hot_stop;
  RECT rc_msg_hint, rc_hot_hint;
  RECT rc_progress, rc_status, rc_header;
  int dpi, base_dpi, chars, words, lines, typed;
  wchar_t status[256], state[48];
  int status_tone, state_tone;
  UINT hot_start_vk, hot_start_mods, hot_stop_vk, hot_stop_mods;
  BOOL hot_start_ok, hot_stop_ok;
  wchar_t hot_start_label[64], hot_stop_label[64];
  int capture, unit_index, unit_hover;
  BOOL compact, progress_marquee, syncing_loops;
  int progress_pos;
  HANDLE thread, stop;
  ULONGLONG run_start;
  BOOL running, finite, inf_opt;
  HANDLE update_thread, update_stop;
  wchar_t *update_path;
  volatile BOOL update_ready;
} App;

static App A;
static HANDLE app_mutex;
static BOOL unit_popup_ready;
static BOOL focus_to_unit;
static BOOL editor_scroll_shown = TRUE;
static int cleanup_ticks;
static BOOL confirm_result, confirm_active;
static int confirm_hover, confirm_focus;
static RECT confirm_rc_cancel, confirm_rc_clear;

static void maybe_apply_update(void);

static int S(int v) { return MulDiv(v, A.dpi, 96); }

static HFONT make_font(int pt, int weight, const wchar_t *face) {
  return CreateFontW(-MulDiv(pt, A.dpi, 72), 0, 0, 0, weight, 0, 0, 0,
      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
      CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, face);
}

static void fill_rect(HDC dc, RECT r, HBRUSH b) { FillRect(dc, &r, b); }

static void flat_frame(HDC dc, RECT r, COLORREF color) {
  HPEN pen = CreatePen(PS_SOLID, 1, color);
  HGDIOBJ op = SelectObject(dc, pen);
  HGDIOBJ ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
  Rectangle(dc, r.left, r.top, r.right, r.bottom);
  SelectObject(dc, ob);
  SelectObject(dc, op);
  DeleteObject(pen);
}

static void hline(HDC dc, int x, int y, int width, COLORREF color) {
  RECT r = { x, y, x + width, y + 1 };
  HBRUSH b = CreateSolidBrush(color);
  FillRect(dc, &r, b);
  DeleteObject(b);
}

static void vline(HDC dc, int x, int y, int height, COLORREF color) {
  RECT r = { x, y, x + 1, y + height };
  HBRUSH b = CreateSolidBrush(color);
  FillRect(dc, &r, b);
  DeleteObject(b);
}

static void draw_str(HDC dc, const wchar_t *s, RECT r, HFONT f, COLORREF c, UINT flags) {
  HGDIOBJ of = SelectObject(dc, f);
  SetTextColor(dc, c);
  SetBkMode(dc, TRANSPARENT);
  DrawTextW(dc, s, -1, &r, flags | DT_NOPREFIX);
  SelectObject(dc, of);
}

static int text_w(HDC dc, HFONT f, const wchar_t *s) {
  HGDIOBJ of = SelectObject(dc, f);
  SIZE sz = {0, 0};
  GetTextExtentPoint32W(dc, s, (int)wcslen(s), &sz);
  SelectObject(dc, of);
  return sz.cx;
}

static COLORREF tone_color(int tone) {
  if (tone == TONE_OK) return CLR_OK;
  if (tone == TONE_WARN) return CLR_WARN;
  if (tone == TONE_ERROR) return CLR_DANGER;
  if (tone == TONE_BUSY) return CLR_ACCENT;
  return CLR_MUTED;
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

static BOOL wait_delay(ULONGLONG ms, HANDLE stop) {
  while (ms > 0) {
    DWORD chunk = ms > 1000 ? 1000 : (DWORD)ms;
    if (WaitForSingleObject(stop, chunk) == WAIT_OBJECT_0) return FALSE;
    ms -= chunk;
  }
  return TRUE;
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
typedef struct {
  wchar_t *text;
  int len, loops;
  ULONGLONG delay;
  BOOL infinite;
  HANDLE stop;
} Run;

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

static void post_error(const wchar_t *text) {
  wchar_t *copy = _wcsdup(text);
  if (copy) PostMessageW(A.hwnd, WM_APP_ERROR, 0, (LPARAM)copy);
}

static DWORD WINAPI typing_thread(LPVOID param) {
  Run *r = (Run *)param;
  ULONGLONG last = 0;
  int passes = 0, typed = 0, total = 0, status = 0, percent = 0;

  wchar_t *norm = malloc((r->len + 1) * sizeof(wchar_t));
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

  if (!r->infinite) total = r->len * r->loops;

  {
    INPUT batch[2050];
    while (!r->infinite ? passes < r->loops : TRUE) {
      if (WaitForSingleObject(r->stop, 0) == WAIT_OBJECT_0) break;
      passes++;
      int n = 0;
      for (int i = 0; i < r->len; i++) {
        if (n > 2040) {
          if (SendInput(n, batch, sizeof(INPUT)) != (UINT)n) {
            post_error(L"Windows blocked the keystrokes. Run Blurt as administrator if the target is elevated.");
            status = 2;
            break;
          }
          n = 0;
        }
        n += char_events(r->text[i], batch + n);
        typed++;
      }
      if (status) break;
      n += char_events(L'\n', batch + n);
      if (n > 0 && SendInput(n, batch, sizeof(INPUT)) != (UINT)n) {
        post_error(L"Windows blocked the keystrokes. Run Blurt as administrator if the target is elevated.");
        status = 2;
        break;
      }
      percent = total > 0 ? (int)((long long)typed * 100 / total) : 0;
      post_progress(percent, typed, &last);
      if (r->delay > 0 && !wait_delay(r->delay, r->stop)) break;
    }
  }

  if (WaitForSingleObject(r->stop, 0) == WAIT_OBJECT_0 && status == 0) status = 1;
  PostMessageW(A.hwnd, WM_APP_PROGRESS, (WPARAM)percent, (LPARAM)typed);
  PostMessageW(A.hwnd, WM_APP_DONE, (WPARAM)passes, (LPARAM)status);
  free(r->text);
  free(r);
  return 0;
}

/* ---------- ui state ---------- */
static void set_status(const wchar_t *text, int tone) {
  StringCchCopyW(A.status, 256, text);
  A.status_tone = tone;
  InvalidateRect(A.hwnd, &A.rc_status, FALSE);
}

static void set_state(const wchar_t *text, int tone) {
  StringCchCopyW(A.state, 48, text);
  A.state_tone = tone;
  InvalidateRect(A.hwnd, &A.rc_header, FALSE);
}

static BOOL is_checked(HWND h) { (void)h; return A.inf_opt; }

static void set_infinite(BOOL on, BOOL update_text) {
  if (A.inf_opt != on) {
    A.inf_opt = on;
    InvalidateRect(A.chk_inf, NULL, TRUE);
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
  wchar_t buf[16], msg[96];
  if (A.inf_opt) {
    set_status(L"Infinite is on.", TONE_MUTED);
    return;
  }
  GetWindowTextW(A.edit_loops, buf, 16);
  int v = _wtoi(buf);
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

static void update_count(void) {
  int len = GetWindowTextLengthW(A.text);
  wchar_t *buf = malloc((len + 1) * sizeof(wchar_t));
  if (!buf) return;
  GetWindowTextW(A.text, buf, len + 1);
  int words = 0;
  BOOL in_word = FALSE;
  for (int i = 0; i < len; i++) {
    BOOL space = iswspace(buf[i]) != 0;
    if (!space && !in_word) { words++; in_word = TRUE; }
    else if (space) in_word = FALSE;
  }
  int lines = 0;
  BOOL line_has_text = FALSE;
  for (int i = 0; i < len; i++) {
    wchar_t ch = buf[i];
    if (ch == L'\r' || ch == L'\n') {
      if (line_has_text) lines++;
      line_has_text = FALSE;
      if (ch == L'\r' && i + 1 < len && buf[i + 1] == L'\n') i++;
    } else if (!iswspace(ch)) {
      line_has_text = TRUE;
    }
  }
  if (line_has_text) lines++;
  free(buf);
  A.chars = len;
  A.words = words;
  A.lines = lines;
  sync_editor_scrollbar(FALSE);
  InvalidateRect(A.hwnd, &A.rc_toolbar, FALSE);
  InvalidateRect(A.gutter, NULL, TRUE);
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
}

static void init_fonts(void) {
  A.f_title = make_font(15, FW_SEMIBOLD, L"Segoe UI");
  A.f_sub = make_font(9, FW_NORMAL, L"Segoe UI");
  A.f_body = make_font(10, FW_NORMAL, L"Segoe UI");
  A.f_chip = make_font(9, FW_SEMIBOLD, L"Segoe UI");
  A.f_button = make_font(10, FW_NORMAL, L"Segoe UI");
  A.f_mono = make_font(10, FW_NORMAL, L"Consolas");
}

static void apply_fonts(void) {
  SendMessageW(A.text, WM_SETFONT, (WPARAM)A.f_mono, TRUE);
  SendMessageW(A.gutter, WM_SETFONT, (WPARAM)A.f_mono, TRUE);
  SendMessageW(A.edit_loops, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.edit_seconds, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.unit, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.chk_inf, WM_SETFONT, (WPARAM)A.f_sub, TRUE);
  HWND smalls[5] = { A.btn_paste, A.btn_copy, A.btn_clear, A.btn_export, A.btn_import };
  for (int i = 0; i < 5; i++) SendMessageW(smalls[i], WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.btn_hot_start, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.btn_hot_stop, WM_SETFONT, (WPARAM)A.f_button, TRUE);
}

static void rebuild_fonts(void) {
  HFONT t = A.f_title, s = A.f_sub, b = A.f_body, c = A.f_chip;
  HFONT u = A.f_button, m = A.f_mono;
  init_fonts();
  apply_fonts();
  DeleteObject(t); DeleteObject(s); DeleteObject(b); DeleteObject(c);
  DeleteObject(u); DeleteObject(m);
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
  int w = clamp_i(r.right - r.left, S(460), wa.right - wa.left);
  int h = clamp_i(r.bottom - r.top, S(360), wa.bottom - wa.top);
  int x = clamp_i(r.left, wa.left, wa.right - w);
  int y = clamp_i(r.top, wa.top, wa.bottom - h);
  SetWindowPos(hwnd, NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
}

static void center_window(HWND hwnd) {
  RECT wa;
  work_area(&wa);
  int w = clamp_i(S(780), S(460), wa.right - wa.left);
  int h = clamp_i(S(700), S(360), wa.bottom - wa.top);
  int x = wa.left + (wa.right - wa.left - w) / 2;
  int y = wa.top + (wa.bottom - wa.top - h) / 2;
  SetWindowPos(hwnd, NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
}

/* ---------- controls ---------- */
static void tooltip_add(HWND tool, const wchar_t *text) {
  if (!A.tooltip || !tool) return;
  TOOLINFOW ti;
  ZeroMemory(&ti, sizeof(ti));
  ti.cbSize = sizeof(ti);
  ti.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
  ti.hwnd = A.hwnd;
  ti.uId = (UINT_PTR)tool;
  ti.lpszText = (LPWSTR)text;
  if (SendMessageW(A.tooltip, TTM_ADDTOOLW, 0, (LPARAM)&ti)) return;
  /* Without a Common Controls v6 manifest the control wants the older,
     shorter TOOLINFO layout. Retry once so tooltips work either way. */
  ti.cbSize = (UINT)(FIELD_OFFSET(TOOLINFOW, lParam) + sizeof(LPARAM));
  SendMessageW(A.tooltip, TTM_ADDTOOLW, 0, (LPARAM)&ti);
}

static void create_tooltips(void) {
  A.tooltip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, NULL,
      WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX, 0, 0, 0, 0,
      A.hwnd, NULL, GetModuleHandleW(NULL), NULL);
  if (!A.tooltip) return;
  SetWindowTheme(A.tooltip, L"", L"");
  SendMessageW(A.tooltip, WM_SETFONT, (WPARAM)A.f_sub, TRUE);
  SendMessageW(A.tooltip, TTM_SETTIPBKCOLOR, (WPARAM)CLR_PANEL2, 0);
  SendMessageW(A.tooltip, TTM_SETTIPTEXTCOLOR, (WPARAM)CLR_TEXT, 0);
  SendMessageW(A.tooltip, TTM_SETMAXTIPWIDTH, 0, S(300));

  tooltip_add(A.btn_import, L"Open a .txt file");
  tooltip_add(A.btn_export, L"Save the editor text as a .txt file");
  tooltip_add(A.btn_paste, L"Replace the editor with text from the clipboard");
  tooltip_add(A.btn_copy, L"Copy all editor text to the clipboard");
  tooltip_add(A.btn_clear, L"Delete all text (asks first)");
  tooltip_add(A.gutter, L"Dimmed numbers mark blank lines.\nBlank lines are skipped when typing.");
}

static void create_controls(HWND hwnd) {
  HINSTANCE inst = GetModuleHandleW(NULL);
  DWORD style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW;

  A.text = CreateWindowExW(0, L"EDIT", NULL,
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_MULTILINE | ES_AUTOHSCROLL |
      ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL,
      0, 0, 10, 10, hwnd, (HMENU)ID_TEXT, inst, NULL);
  SendMessageW(A.text, EM_SETLIMITTEXT, 0x7FFFFFFE, 0);
  SetWindowTheme(A.text, L"DarkMode_Explorer", NULL);

  A.gutter = CreateWindowExW(0, L"STATIC", NULL,
      WS_CHILD | WS_VISIBLE | SS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_GUTTER, inst, NULL);

  A.edit_loops = CreateWindowExW(0, L"EDIT", L"1",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER | ES_CENTER,
      0, 0, 10, 10, hwnd, (HMENU)ID_LOOPS, inst, NULL);
  A.edit_seconds = CreateWindowExW(0, L"EDIT", L"0",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_CENTER,
      0, 0, 10, 10, hwnd, (HMENU)ID_SECONDS, inst, NULL);

  A.unit = CreateWindowExW(0, L"BUTTON", UNIT_NAMES[0], style,
      0, 0, 10, 10, hwnd, (HMENU)ID_UNIT, inst, NULL);

  A.chk_inf = CreateWindowExW(0, L"BUTTON", L"Infinite", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_INF, inst, NULL);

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

  A.btn_hot_start = CreateWindowExW(0, L"BUTTON", L"F8", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_HOT_START, inst, NULL);
  A.btn_hot_stop = CreateWindowExW(0, L"BUTTON", L"F9", style,
      0, 0, 10, 10, hwnd, (HMENU)ID_HOT_STOP, inst, NULL);

  A.progress = CreateWindowExW(0, L"STATIC", NULL,
      WS_CHILD | WS_VISIBLE | SS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_PROGRESS, inst, NULL);

  apply_fonts();
  create_tooltips();
}

static void refresh_hotkey_labels(void) {
  if (!A.btn_hot_start || !A.btn_hot_stop) return;
  const wchar_t *waiting = A.compact ? L"Press key" : L"Press a key...";
  SetWindowTextW(A.btn_hot_start,
      A.capture == ID_HOT_START ? waiting : A.hot_start_label);
  SetWindowTextW(A.btn_hot_stop,
      A.capture == ID_HOT_STOP ? waiting : A.hot_stop_label);
}

/* ---------- layout ---------- */
static void set_rect(RECT *r, int l, int t, int right, int bottom) {
  r->left = l; r->top = t; r->right = right; r->bottom = bottom;
}

static void layout(void) {
  RECT rc;
  GetClientRect(A.hwnd, &rc);
  int W = rc.right, H = rc.bottom;
  A.compact = H < S(520);
  int m = A.compact ? S(12) : S(16);
  int gap = A.compact ? S(10) : S(14);
  int outer = A.compact ? S(6) : S(8);
  int header_h = A.compact ? S(36) : S(48);
  int toolbar_h = A.compact ? S(26) : S(30);
  int status_h = A.compact ? S(20) : S(24);
  int prog_h = S(4);

  set_rect(&A.rc_header, m, outer, W - m, outer + header_h);

  int toolbar_y = A.rc_header.bottom + outer;
  set_rect(&A.rc_toolbar, m, toolbar_y, W - m, toolbar_y + toolbar_h);

  HDC dc = GetDC(A.hwnd);
  HWND small_btns[5] = { A.btn_import, A.btn_export, A.btn_paste, A.btn_copy, A.btn_clear };
  const wchar_t *small_labels[5] = { L"Import", L"Export", L"Paste", L"Copy", L"Clear" };
  int small_w[5], total_w = 0;
  for (int i = 0; i < 5; i++) {
    small_w[i] = text_w(dc, A.f_body, small_labels[i]) + (A.compact ? S(14) : S(22));
    if (small_w[i] < (A.compact ? S(44) : S(52))) small_w[i] = A.compact ? S(44) : S(52);
    total_w += small_w[i];
  }
  ReleaseDC(A.hwnd, dc);
  total_w += 4 * gap;

  int bx = A.rc_toolbar.right - total_w;
  if (bx < A.rc_toolbar.left) bx = A.rc_toolbar.left;
  for (int i = 0; i < 5; i++) {
    MoveWindow(small_btns[i], bx, toolbar_y, small_w[i], toolbar_h, TRUE);
    bx += small_w[i] + gap;
  }
  set_rect(&A.rc_count, A.rc_toolbar.left, A.rc_toolbar.top, bx - gap, A.rc_toolbar.bottom);
  if (A.rc_count.right < A.rc_count.left) A.rc_count.right = A.rc_count.left;

  int gutter_w = A.compact ? S(34) : S(42);
  int text_y = A.rc_toolbar.bottom + outer;
  int status_y = H - m - status_h;
  int prog_y = status_y - outer - prog_h;

  int pad = A.compact ? S(8) : S(12);
  int label_h = A.compact ? S(10) : S(12);
  int field_h = A.compact ? S(22) : S(26);
  int group_label = A.compact ? S(10) : S(16);
  int field_w = A.compact ? S(44) : S(52);
  int unit_w = A.compact ? S(76) : S(86);
  int second_offset = A.compact ? S(84) : S(108);
  int unit_gap = A.compact ? S(14) : S(18);
  int run_w = A.compact ? S(262) : S(320);
  int run_needed = field_w + second_offset + field_w + unit_gap + unit_w;
  if (run_w < run_needed) run_w = run_needed;
  int min_hot_w = A.compact ? S(130) : S(200);
  int hint_h = A.compact ? S(17) : S(18);
  int hint_gap = A.compact ? S(2) : S(4);
  int field_gap = A.compact ? S(12) : S(14);
  int group_h = group_label + label_h + field_gap +
      field_h + hint_gap + hint_h + S(2);
  int avail = W - 2 * m - 2 * pad - gap;
  BOOL side_by_side = avail >= run_w + min_hot_w;
  int card_h = pad * 2 + (side_by_side ? group_h : group_h * 2 + gap);
  int card_y = prog_y - outer - card_h;
  int text_h = card_y - outer - text_y;
  if (text_h < S(40)) text_h = S(40);

  int editor_right = W - m;
  int editor_bottom = text_y + text_h;
  set_rect(&A.rc_editor, m, text_y, editor_right, editor_bottom);
  set_rect(&A.rc_gutter, m + 1, text_y + 1, m + gutter_w, editor_bottom - 1);
  set_rect(&A.rc_text, m + gutter_w + 1, text_y + 1, editor_right - 1, editor_bottom - 1);
  MoveWindow(A.gutter, A.rc_gutter.left, A.rc_gutter.top,
      A.rc_gutter.right - A.rc_gutter.left, A.rc_gutter.bottom - A.rc_gutter.top, TRUE);
  MoveWindow(A.text, A.rc_text.left, A.rc_text.top,
      A.rc_text.right - A.rc_text.left, A.rc_text.bottom - A.rc_text.top, TRUE);
  sync_editor_scrollbar(TRUE);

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

  int chk_w = A.compact ? S(64) : S(78);
  int fy = A.rc_msg.top + group_label + label_h + field_gap;
  set_rect(&A.rc_loops, A.rc_msg.left, fy, A.rc_msg.left + field_w, fy + field_h);
  set_rect(&A.rc_seconds, A.rc_loops.right + second_offset, fy,
      A.rc_loops.right + second_offset + field_w, fy + field_h);
  set_rect(&A.rc_unit, A.rc_seconds.right + unit_gap, fy,
      A.rc_seconds.right + unit_gap + unit_w, fy + field_h);
  MoveWindow(A.edit_loops, A.rc_loops.left + 1, A.rc_loops.top + 1,
      A.rc_loops.right - A.rc_loops.left - 2,
      A.rc_loops.bottom - A.rc_loops.top - 2, TRUE);
  MoveWindow(A.edit_seconds, A.rc_seconds.left + 1, A.rc_seconds.top + 1,
      A.rc_seconds.right - A.rc_seconds.left - 2,
      A.rc_seconds.bottom - A.rc_seconds.top - 2, TRUE);
  MoveWindow(A.unit, A.rc_unit.left, A.rc_unit.top,
      A.rc_unit.right - A.rc_unit.left, A.rc_unit.bottom - A.rc_unit.top, TRUE);
  MoveWindow(A.chk_inf, A.rc_loops.right + gap, fy,
      chk_w, field_h, TRUE);

  int hy = A.rc_hot.top + group_label + label_h + field_gap;
  int hot_btn_w = (A.rc_hot.right - A.rc_hot.left - gap) / 2;
  set_rect(&A.rc_hot_start, A.rc_hot.left, hy,
      A.rc_hot.left + hot_btn_w, hy + field_h);
  set_rect(&A.rc_hot_stop, A.rc_hot_start.right + gap, hy,
      A.rc_hot.right, hy + field_h);
  MoveWindow(A.btn_hot_start, A.rc_hot_start.left, A.rc_hot_start.top,
      A.rc_hot_start.right - A.rc_hot_start.left,
      A.rc_hot_start.bottom - A.rc_hot_start.top, TRUE);
  MoveWindow(A.btn_hot_stop, A.rc_hot_stop.left, A.rc_hot_stop.top,
      A.rc_hot_stop.right - A.rc_hot_stop.left,
      A.rc_hot_stop.bottom - A.rc_hot_stop.top, TRUE);

  set_rect(&A.rc_msg_hint, A.rc_msg.left, A.rc_loops.bottom + hint_gap,
      A.rc_msg.right, A.rc_loops.bottom + hint_gap + hint_h);
  set_rect(&A.rc_hot_hint, A.rc_hot.left, A.rc_hot_start.bottom + hint_gap,
      A.rc_hot.right, A.rc_hot_start.bottom + hint_gap + hint_h);

  set_rect(&A.rc_progress, m, prog_y, W - m, prog_y + prog_h);
  MoveWindow(A.progress, A.rc_progress.left, A.rc_progress.top,
      A.rc_progress.right - A.rc_progress.left,
      A.rc_progress.bottom - A.rc_progress.top, TRUE);
  set_rect(&A.rc_status, m, status_y, W - m, status_y + status_h);

  refresh_hotkey_labels();
  InvalidateRect(A.hwnd, NULL, FALSE);
}

/* ---------- painting ---------- */
static void paint(HDC dc, RECT client) {
  int gl = A.compact ? S(10) : S(16);
  int vo = A.compact ? S(2) : S(6);
  int label_draw_h = S(17);
  int sep = A.compact ? S(6) : S(8);
  fill_rect(dc, client, brush_bg());

  hline(dc, A.rc_header.left, A.rc_header.bottom - 1,
        A.rc_header.right - A.rc_header.left, CLR_BORDER);
  draw_str(dc, APP_NAME, A.rc_header, A.f_title, CLR_TEXT,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  RECT ver = A.rc_header;
  draw_str(dc, APP_VERSION, ver, A.f_sub, CLR_FAINT,
      DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

  fill_rect(dc, A.rc_editor, A.b_edit);
  flat_frame(dc, A.rc_editor, (A.running || GetFocus() == A.text) ? CLR_ACCENT : CLR_BORDER);
  vline(dc, A.rc_gutter.right, A.rc_editor.top + 1,
        A.rc_editor.bottom - A.rc_editor.top - 2, CLR_FAINT);

  fill_rect(dc, A.rc_card, A.b_panel);
  flat_frame(dc, A.rc_card, CLR_BORDER);
  if (A.rc_hot.left > A.rc_msg.right) {
    vline(dc, (A.rc_msg.right + A.rc_hot.left) / 2, A.rc_card.top + sep,
          A.rc_card.bottom - A.rc_card.top - sep * 2, CLR_BORDER);
  } else if (A.rc_hot.top > A.rc_msg.bottom) {
    hline(dc, A.rc_card.left + sep, (A.rc_msg.bottom + A.rc_hot.top) / 2,
          A.rc_card.right - A.rc_card.left - sep * 2, CLR_BORDER);
  }

  int label_y = A.rc_msg.top + gl + vo;
  RECT group = { A.rc_msg.left, A.rc_msg.top + S(2), A.rc_msg.right,
                 A.rc_msg.top + S(2) + gl };
  draw_str(dc, L"RUN", group, A.f_chip, CLR_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
  group.left = A.rc_hot.left;
  group.right = A.rc_hot.right;
  group.top = A.rc_hot.top + S(2);
  group.bottom = group.top + gl;
  draw_str(dc, L"HOTKEYS", group, A.f_chip, CLR_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

  RECT lr = { A.rc_msg.left, label_y, A.rc_loops.right, label_y + label_draw_h };
  draw_str(dc, L"Loops", lr, A.f_sub, CLR_MUTED, DT_LEFT | DT_TOP | DT_SINGLELINE);
  RECT sr = { A.rc_seconds.left, label_y, A.rc_seconds.right, label_y + label_draw_h };
  draw_str(dc, L"Delay", sr, A.f_sub, CLR_MUTED,
      DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);

  fill_rect(dc, A.rc_loops, A.b_bg);
  flat_frame(dc, A.rc_loops, CLR_BORDER);
  fill_rect(dc, A.rc_seconds, A.b_bg);
  flat_frame(dc, A.rc_seconds, CLR_BORDER);

  int hot_label_y = A.rc_hot.top + gl + vo;
  RECT start_label = { A.rc_hot_start.left, hot_label_y,
                       A.rc_hot_start.right, hot_label_y + label_draw_h };
  RECT stop_label = { A.rc_hot_stop.left, hot_label_y,
                      A.rc_hot_stop.right, hot_label_y + label_draw_h };
  draw_str(dc, A.compact ? L"Start Key" : L"Start Hotkey", start_label, A.f_sub,
      A.capture == ID_HOT_START ? CLR_TEXT : CLR_MUTED,
      DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);
  draw_str(dc, A.compact ? L"Stop Key" : L"Stop Hotkey", stop_label, A.f_sub,
      A.capture == ID_HOT_STOP ? CLR_TEXT : CLR_MUTED,
      DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);

  wchar_t run_hint[128];
  StringCchPrintfW(run_hint, 128, L"%s starts. %s stops. 0 = no delay.",
      A.hot_start_ok ? A.hot_start_label : L"Start key",
      A.hot_stop_ok ? A.hot_stop_label : L"Stop key");
  draw_str(dc, run_hint, A.rc_msg_hint, A.f_sub, CLR_FAINT,
      DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);
  const wchar_t *hot_hint = A.capture
      ? (A.compact ? L"Esc cancels" : L"Press a key. Esc cancels.")
      : (A.compact ? L"Click to change" : L"Click either hotkey to change");
  draw_str(dc, hot_hint, A.rc_hot_hint, A.f_sub,
      A.capture ? CLR_ACCENT
          : ((A.hot_start_ok && A.hot_stop_ok) ? CLR_FAINT : CLR_WARN),
      DT_CENTER | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);

  wchar_t c1[32], c2[32], c3[32], count[128], count_short[128];
  fmt_int(A.chars, c1, 32);
  fmt_int(A.words, c2, 32);
  fmt_int(A.lines, c3, 32);
  StringCchPrintfW(count, 128, L"%s chars - %s words - %s lines", c1, c2, c3);
  const wchar_t *count_text = count;
  if (text_w(dc, A.f_sub, count) > A.rc_count.right - A.rc_count.left) {
    StringCchPrintfW(count_short, 128, L"%s ch - %s wd - %s ln", c1, c2, c3);
    count_text = count_short;
  }
  draw_str(dc, count_text, A.rc_count, A.f_sub, CLR_FAINT,
      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

  int bw = text_w(dc, A.f_chip, A.state) + S(26);
  RECT pr = A.rc_status;
  pr.right = pr.left + bw;
  if (pr.right > A.rc_status.right) pr.right = A.rc_status.right;
  BOOL busy = A.state_tone == TONE_BUSY;
  fill_rect(dc, pr, busy ? A.b_accent_soft : A.b_panel);
  flat_frame(dc, pr, busy ? CLR_ACCENT : CLR_BORDER);
  RECT dot = { pr.left + S(8), pr.top + (pr.bottom - pr.top - S(6)) / 2,
               pr.left + S(14), pr.top + (pr.bottom - pr.top - S(6)) / 2 + S(6) };
  HBRUSH dot_brush = CreateSolidBrush(tone_color(A.state_tone));
  fill_rect(dc, dot, dot_brush);
  DeleteObject(dot_brush);
  RECT sr2 = { pr.left + S(19), pr.top, pr.right - S(7), pr.bottom };
  draw_str(dc, A.state, sr2, A.f_chip, tone_color(A.state_tone),
      DT_LEFT | DT_VCENTER | DT_SINGLELINE);

  if (A.status[0] && A.rc_status.right > pr.right + S(10)) {
    RECT msg = { pr.right + S(10), A.rc_status.top, A.rc_status.right, A.rc_status.bottom };
    draw_str(dc, A.status, msg, A.f_sub, status_color(A.status_tone),
        DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
  }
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

static void draw_line_numbers(HDC dc, RECT item) {
  int count = (int)SendMessageW(A.text, EM_GETLINECOUNT, 0, 0);
  int first = (int)SendMessageW(A.text, EM_GETFIRSTVISIBLELINE, 0, 0);
  RECT fmt;
  HGDIOBJ of = SelectObject(dc, A.f_mono);
  SendMessageW(A.text, EM_GETRECT, 0, (LPARAM)&fmt);
  int bottom = item.top + fmt.bottom;
  if (first < 0) first = 0;
  for (int i = 0; first + i < count; i++) {
    int idx = (int)SendMessageW(A.text, EM_LINEINDEX, first + i, 0);
    if (idx < 0) continue;
    LRESULT pos = SendMessageW(A.text, EM_POSFROMCHAR, (WPARAM)idx, 0);
    if (pos == -1) continue;
    int y = item.top + (short)HIWORD(pos);
    if (y >= bottom) break;
    if (y + S(18) <= item.top) continue;
    wchar_t num[32];
    StringCchPrintfW(num, 32, L"%d.", first + i + 1);
    RECT r = { item.left, y, item.right - S(5), y + S(18) };
    draw_str(dc, num, r, A.f_mono,
        line_is_blank(first + i, idx) ? CLR_GUTTER_DIM : CLR_FAINT,
        DT_RIGHT | DT_TOP | DT_SINGLELINE);
  }
  SelectObject(dc, of);
}

/* ---------- owner draw ---------- */
static void draw_item(LPDRAWITEMSTRUCT d) {
  HDC dc = d->hDC;
  BOOL pressed = (d->itemState & ODS_SELECTED) != 0;

  if (d->CtlID == ID_PROGRESS) {
    RECT r = d->rcItem;
    fill_rect(dc, r, A.b_bg);
    flat_frame(dc, r, CLR_BORDER);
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
    fill_rect(dc, d->rcItem, A.b_panel2);
    draw_line_numbers(dc, d->rcItem);
    return;
  }

  if (d->CtlID == ID_INF) {
    fill_rect(dc, d->rcItem, pressed ? A.b_panel2 : A.b_panel);
    int box = S(14);
    RECT b = { d->rcItem.left + S(1),
               d->rcItem.top + (d->rcItem.bottom - d->rcItem.top - box) / 2, 0, 0 };
    b.right = b.left + box;
    b.bottom = b.top + box;
    BOOL on = is_checked(d->hwndItem);
    fill_rect(dc, b, on ? A.b_accent : A.b_bg);
    flat_frame(dc, b, on ? CLR_ACCENT : CLR_BORDER);
    if (on) {
      HPEN pen = CreatePen(PS_SOLID, S(2), CLR_DARK);
      HGDIOBJ op = SelectObject(dc, pen);
      MoveToEx(dc, b.left + S(3), b.top + S(7), NULL);
      LineTo(dc, b.left + S(6), b.top + S(10));
      LineTo(dc, b.left + S(11), b.top + S(4));
      SelectObject(dc, op);
      DeleteObject(pen);
    }
    wchar_t label[64];
    GetWindowTextW(d->hwndItem, label, 64);
    RECT tr = { b.right + S(6), d->rcItem.top, d->rcItem.right, d->rcItem.bottom };
    draw_str(dc, label, tr, A.f_body, on ? CLR_TEXT : CLR_MUTED,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    return;
  }

  if (d->CtlID == ID_UNIT) {
    fill_rect(dc, d->rcItem, pressed ? A.b_panel : A.b_panel2);
    flat_frame(dc, d->rcItem, CLR_BORDER);
    RECT tr = { d->rcItem.left + S(10), d->rcItem.top,
                d->rcItem.right - S(18), d->rcItem.bottom };
    int ui = A.unit_index < 0 ? 0 : (A.unit_index > 5 ? 5 : A.unit_index);
    draw_str(dc, UNIT_NAMES[ui], tr, A.f_body, CLR_TEXT,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    int cx = d->rcItem.right - S(12);
    int cy = (d->rcItem.top + d->rcItem.bottom) / 2;
    HPEN pen = CreatePen(PS_SOLID, S(1), CLR_MUTED);
    HGDIOBJ op = SelectObject(dc, pen);
    MoveToEx(dc, cx - S(3), cy - S(1), NULL);
    LineTo(dc, cx, cy + S(2));
    LineTo(dc, cx + S(3), cy - S(1));
    SelectObject(dc, op);
    DeleteObject(pen);
    return;
  }

  if (d->CtlID == ID_HOT_START || d->CtlID == ID_HOT_STOP) {
    BOOL capturing = (A.capture == d->CtlID);
    BOOL active = d->CtlID == ID_HOT_START ? A.hot_start_ok : A.hot_stop_ok;
    COLORREF marker = capturing ? CLR_ACCENT : (active ? CLR_OK : CLR_WARN);
    if (capturing) {
      HBRUSH b = CreateSolidBrush(CLR_ACCENT_SOFT);
      fill_rect(dc, d->rcItem, b);
      DeleteObject(b);
    } else {
      fill_rect(dc, d->rcItem, pressed ? A.b_panel : A.b_panel2);
    }
    flat_frame(dc, d->rcItem, marker);
    wchar_t hot_label[96];
    GetWindowTextW(d->hwndItem, hot_label, 96);
    RECT tr = d->rcItem;
    tr.left += S(4);
    draw_str(dc, hot_label, tr, A.f_button, CLR_TEXT,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    return;
  }

  wchar_t label[96];
  GetWindowTextW(d->hwndItem, label, 96);
  BOOL capturing = (A.capture == d->CtlID);
  HBRUSH bg = capturing ? A.b_accent : (pressed ? A.b_panel : A.b_panel2);
  COLORREF border = capturing ? CLR_ACCENT : CLR_BORDER;
  COLORREF fg = capturing ? CLR_DARK : CLR_TEXT;
  fill_rect(dc, d->rcItem, bg);
  flat_frame(dc, d->rcItem, border);
  draw_str(dc, label, d->rcItem, A.f_button, fg,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

/* ---------- clear confirmation ---------- */
static void confirm_layout(HWND hwnd) {
  RECT rc;
  GetClientRect(hwnd, &rc);
  int pad = S(18);
  int btn_h = S(28);
  int gap = S(10);
  HDC dc = GetDC(hwnd);
  int clear_w = text_w(dc, A.f_button, L"Clear") + S(30);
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
  fill_rect(dc, client, A.b_panel);
  flat_frame(dc, client, CLR_BORDER);
  int pad = S(18);
  HICON icon = LoadIconW(NULL, IDI_WARNING);
  if (icon) DrawIconEx(dc, pad, pad + S(1), icon, S(20), S(20), 0, NULL, DI_NORMAL);
  RECT title = { pad + S(30), pad - S(4), client.right - pad, pad + S(22) };
  draw_str(dc, L"Clear text", title, A.f_title, CLR_TEXT,
      DT_LEFT | DT_TOP | DT_SINGLELINE);
  RECT body = { pad, pad + S(44), client.right - pad, confirm_rc_cancel.top - S(22) };
  draw_str(dc, L"Clear all text? This cannot be undone.", body, A.f_body, CLR_MUTED,
      DT_LEFT | DT_TOP | DT_WORDBREAK);
  hline(dc, pad, confirm_rc_cancel.top - S(12),
        client.right - pad * 2, CLR_BORDER);

  BOOL cancel_hot = confirm_hover == 0;
  BOOL cancel_focus = confirm_focus == 0;
  fill_rect(dc, confirm_rc_cancel, A.b_panel2);
  flat_frame(dc, confirm_rc_cancel,
      cancel_focus ? CLR_ACCENT : (cancel_hot ? CLR_MUTED : CLR_BORDER));
  draw_str(dc, L"Cancel", confirm_rc_cancel, A.f_button, CLR_TEXT,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);

  BOOL clear_hot = confirm_hover == 1;
  BOOL clear_focus = confirm_focus == 1;
  fill_rect(dc, confirm_rc_clear, clear_hot ? A.b_danger_bg : A.b_panel2);
  flat_frame(dc, confirm_rc_clear,
      clear_focus ? CLR_ACCENT : (clear_hot ? CLR_DANGER : CLR_BORDER));
  draw_str(dc, L"Clear", confirm_rc_clear, A.f_button, CLR_DANGER,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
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
      confirm_paint(hwnd, dc, rc);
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

static BOOL confirm_clear(HWND owner) {
  confirm_result = FALSE;
  confirm_active = TRUE;
  confirm_hover = -1;
  confirm_focus = 0;
  RECT or;
  GetWindowRect(owner, &or);
  int w = S(390), h = S(178);
  int x = or.left + ((or.right - or.left) - w) / 2;
  int y = or.top + ((or.bottom - or.top) - h) / 2;
  HWND dlg = CreateWindowExW(0,
      CONFIRM_CLASS, L"", WS_POPUP, x, y, w, h, owner, NULL,
      GetModuleHandleW(NULL), NULL);
  if (!dlg) return FALSE;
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
  EnableWindow(owner, TRUE);
  SetForegroundWindow(owner);
  return confirm_result;
}

/* ---------- settings ---------- */
static void apply_hotkey(int id, UINT mods, UINT vk) {
  UINT *set_mods = id == 1 ? &A.hot_start_mods : &A.hot_stop_mods;
  UINT *set_vk = id == 1 ? &A.hot_start_vk : &A.hot_stop_vk;
  BOOL *ok = id == 1 ? &A.hot_start_ok : &A.hot_stop_ok;
  wchar_t *label = id == 1 ? A.hot_start_label : A.hot_stop_label;
  UnregisterHotKey(A.hwnd, id);
  *ok = vk && RegisterHotKey(A.hwnd, id, mods | MOD_NOREPEAT, vk);
  if (*ok) {
    *set_mods = mods;
    *set_vk = vk;
    key_name(mods, vk, label, 64);
  } else {
    StringCchCopyW(label, 64, L"Unavailable");
  }
  refresh_hotkey_labels();
  if (id == 1) InvalidateRect(A.btn_hot_start, NULL, TRUE);
  else InvalidateRect(A.btn_hot_stop, NULL, TRUE);
  InvalidateRect(A.hwnd, &A.rc_header, FALSE);
}

static void load_settings(void) {
  wchar_t ini[MAX_PATH], txt[MAX_PATH], buf[128];
  int loops, infinite, unit;

  config_path(ini, MAX_PATH, L"settings.ini");
  config_path(txt, MAX_PATH, L"last.txt");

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

  UINT start_mods = (UINT)GetPrivateProfileIntW(L"ui", L"hot_start_mods", 0, ini);
  UINT start_vk = (UINT)GetPrivateProfileIntW(L"ui", L"hot_start_vk", VK_F8, ini);
  UINT stop_mods = (UINT)GetPrivateProfileIntW(L"ui", L"hot_stop_mods", 0, ini);
  UINT stop_vk = (UINT)GetPrivateProfileIntW(L"ui", L"hot_stop_vk", VK_F9, ini);
  apply_hotkey(1, start_mods, start_vk);
  if (stop_mods == A.hot_start_mods && stop_vk == A.hot_start_vk && A.hot_start_ok) {
    stop_mods = 0;
    stop_vk = VK_F9;
  }
  apply_hotkey(2, stop_mods, stop_vk);

  wchar_t *text = file_read_utf8(txt);
  if (text) {
    SetWindowTextW(A.text, text);
    free(text);
  }
  update_count();

  int x = (int)GetPrivateProfileIntW(L"ui", L"x", -99999, ini);
  int y = (int)GetPrivateProfileIntW(L"ui", L"y", -99999, ini);
  int w = (int)GetPrivateProfileIntW(L"ui", L"w", 0, ini);
  int h = (int)GetPrivateProfileIntW(L"ui", L"h", 0, ini);
  if (w >= S(460) && h >= S(360)) {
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
  wchar_t ini[MAX_PATH], txt[MAX_PATH], buf[128];
  config_path(ini, MAX_PATH, L"settings.ini");
  config_path(txt, MAX_PATH, L"last.txt");

  GetWindowTextW(A.edit_loops, buf, 128);
  if (A.inf_opt || !buf[0]) StringCchCopyW(buf, 128, A.inf_opt ? L"0" : L"1");
  WritePrivateProfileStringW(L"ui", L"loops", buf, ini);
  GetWindowTextW(A.edit_seconds, buf, 128);
  WritePrivateProfileStringW(L"ui", L"seconds", buf, ini);
  StringCchPrintfW(buf, 128, L"%d", A.unit_index);
  WritePrivateProfileStringW(L"ui", L"unit", buf, ini);
  WritePrivateProfileStringW(L"ui", L"infinite", A.inf_opt ? L"1" : L"0", ini);
  StringCchPrintfW(buf, 128, L"%u", A.hot_start_mods);
  WritePrivateProfileStringW(L"ui", L"hot_start_mods", buf, ini);
  StringCchPrintfW(buf, 128, L"%u", A.hot_start_vk);
  WritePrivateProfileStringW(L"ui", L"hot_start_vk", buf, ini);
  StringCchPrintfW(buf, 128, L"%u", A.hot_stop_mods);
  WritePrivateProfileStringW(L"ui", L"hot_stop_mods", buf, ini);
  StringCchPrintfW(buf, 128, L"%u", A.hot_stop_vk);
  WritePrivateProfileStringW(L"ui", L"hot_stop_vk", buf, ini);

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

  wchar_t *text = window_text(A.text);
  if (text) {
    file_write_utf8(txt, text);
    free(text);
  }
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

static void close_unit_popup(void) {
  HWND h = A.unit_popup;
  if (!h) return;
  A.unit_popup = NULL;
  unit_popup_ready = FALSE;
  focus_to_unit = TRUE;
  DestroyWindow(h);
  focus_to_unit = FALSE;
  if (A.unit && IsWindowVisible(A.unit)) SetFocus(A.unit);
}

static void choose_unit(int idx) {
  if (idx < 0 || idx > 5) return;
  A.unit_index = idx;
  SetWindowTextW(A.unit, UNIT_NAMES[idx]);
  save_settings();
  InvalidateRect(A.unit, NULL, TRUE);
  close_unit_popup();
}

static LRESULT CALLBACK unit_popup_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      RECT rc;
      GetClientRect(hwnd, &rc);
      fill_rect(dc, rc, A.b_panel);
      flat_frame(dc, rc, CLR_BORDER);
      int row_h = unit_row_height();
      for (int i = 0; i < 6; i++) {
        RECT r = { 1, 1 + i * row_h, rc.right - 1, 1 + (i + 1) * row_h };
        if (i == A.unit_hover) fill_rect(dc, r, A.b_panel2);
        if (i == A.unit_index) {
          RECT bar = { r.left, r.top + S(3), r.left + S(2), r.bottom - S(3) };
          fill_rect(dc, bar, A.b_accent);
        }
        RECT tr = { r.left + S(10), r.top, r.right - S(6), r.bottom };
        draw_str(dc, UNIT_NAMES[i], tr, A.f_body,
            i == A.unit_index ? CLR_TEXT : CLR_MUTED,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        if (i < 5)
          hline(dc, r.left + S(8), r.bottom, r.right - r.left - S(16), CLR_BORDER);
      }
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_MOUSEMOVE: {
      int idx = unit_row_at(hwnd, GET_Y_LPARAM(lp));
      if (idx != A.unit_hover) {
        A.unit_hover = idx;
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
      int idx = A.unit_hover;
      if (wp == VK_UP) idx = idx <= 0 ? 5 : idx - 1;
      else if (wp == VK_DOWN) idx = idx >= 5 ? 0 : idx + 1;
      else if (wp == VK_HOME) idx = 0;
      else if (wp == VK_END) idx = 5;
      else if (wp == VK_RETURN) { choose_unit(A.unit_hover); return 0; }
      else if (wp == VK_ESCAPE) { close_unit_popup(); return 0; }
      else return 0;
      if (idx != A.unit_hover) {
        A.unit_hover = idx;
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

static void open_unit_popup(void) {
  if (A.unit_popup) { close_unit_popup(); return; }
  RECT b, wa;
  GetWindowRect(A.unit, &b);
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
  A.unit_hover = A.unit_index;
  unit_popup_ready = FALSE;
  ShowWindow(A.unit_popup, SW_SHOW);
  SetFocus(A.unit_popup);
  unit_popup_ready = TRUE;
  InvalidateRect(A.unit_popup, NULL, TRUE);
}

/* ---------- actions ---------- */
static int read_int(HWND h, int fallback, int lo, int hi) {
  wchar_t buf[32];
  GetWindowTextW(h, buf, 32);
  if (!buf[0]) return fallback;
  int v = _wtoi(buf);
  if (v < lo) v = lo;
  if (v > hi) v = hi;
  return v;
}

static BOOL is_our_window(HWND h) {
  return h && (GetAncestor(h, GA_ROOT) == A.hwnd ||
               GetAncestor(h, GA_ROOTOWNER) == A.hwnd);
}

static void stop_typing(void) {
  if (!A.running) return;
  SetEvent(A.stop);
  set_state(L"Stopping", TONE_WARN);
  set_status(L"Finishing the current pass.", TONE_WARN);
}

static void start_typing(void) {
  if (A.running) {
    set_status(L"A run is already active.", TONE_MUTED);
    return;
  }
  HWND fg = GetForegroundWindow();
  if (is_our_window(fg)) {
    set_status(L"Blurt does not type into itself. Focus another window first.", TONE_WARN);
    return;
  }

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
  run->stop = CreateEventW(NULL, TRUE, FALSE, NULL);
  if (!run->stop) { free(raw); free(run); return; }

  A.stop = run->stop;
  A.running = TRUE;
  A.finite = !run->infinite;
  A.typed = 0;
  A.run_start = GetTickCount64();
  A.thread = CreateThread(NULL, 0, typing_thread, run, 0, NULL);

  InvalidateRect(A.hwnd, &A.rc_editor, FALSE);

  A.progress_pos = 0;
  A.progress_marquee = run->infinite;
  InvalidateRect(A.progress, NULL, FALSE);
  if (run->infinite) SetTimer(A.hwnd, 2, 50, NULL);
  set_state(L"Typing", TONE_BUSY);
  set_status(L"Sending text to the focused window.", TONE_BUSY);
}

static void finish_run(int passes, int status) {
  ULONGLONG elapsed = GetTickCount64() - A.run_start;
  A.running = FALSE;
  KillTimer(A.hwnd, 2);
  A.progress_marquee = FALSE;
  A.progress_pos = (A.finite && status == 0) ? 100 : A.progress_pos;
  InvalidateRect(A.progress, NULL, FALSE);
  InvalidateRect(A.hwnd, &A.rc_editor, FALSE);

  if (status == 1) {
    wchar_t c[32], msg[128];
    fmt_int(A.typed, c, 32);
    StringCchPrintfW(msg, 128, L"Stopped after %s characters.", c);
    set_status(msg, TONE_WARN);
    set_state(L"Stopped", TONE_WARN);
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
    set_state(L"Done", TONE_OK);
  }

  if (A.thread) {
    WaitForSingleObject(A.thread, 500);
    CloseHandle(A.thread);
    A.thread = NULL;
  }
  if (A.stop) {
    CloseHandle(A.stop);
    A.stop = NULL;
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

static DWORD WINAPI update_thread(LPVOID param) {
  (void)param;
  for (;;) {
    DWORD exe_size = 0;
    char *exe;
    wchar_t *tag, path[MAX_PATH], temp[MAX_PATH], dest[MAX_PATH];
    HANDLE f;

    if (WaitForSingleObject(A.update_stop, 60000) == WAIT_OBJECT_0) break;

    tag = latest_tag();
    if (!tag) continue;
    if (!version_newer(tag, APP_VERSION)) { free(tag); continue; }
    StringCchPrintfW(path, MAX_PATH,
        L"/nawaf49/blurt/releases/download/%s/Blurt.exe", tag);
    free(tag);

    exe = http_get(L"github.com", path, &exe_size);
    if (!exe || exe_size < 10000 || exe[0] != 'M' || exe[1] != 'Z') {
      free(exe); continue;
    }
    GetTempPathW(MAX_PATH, temp);
    StringCchPrintfW(dest, MAX_PATH, L"%sBlurt-update.exe", temp);
    f = CreateFileW(dest, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f != INVALID_HANDLE_VALUE) {
      DWORD written = 0;
      WriteFile(f, exe, exe_size, &written, NULL);
      CloseHandle(f);
      if (written == exe_size) {
        free(A.update_path);
        A.update_path = _wcsdup(dest);
        A.update_ready = TRUE;
        PostMessageW(A.hwnd, WM_APP_UPDATE, 0, 0);
        free(exe);
        break;
      }
    }
    free(exe);
  }
  return 0;
}

static void discard_update(void) {
  if (A.update_path) DeleteFileW(A.update_path);
  free(A.update_path);
  A.update_path = NULL;
  A.update_ready = FALSE;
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
  }
  PostMessageW(A.hwnd, WM_CLOSE, 0, 0);
}

/* ---------- hotkey capture ---------- */
static void set_hot_label(int id, const wchar_t *text) {
  if (id == ID_HOT_START) SetWindowTextW(A.btn_hot_start, text);
  else SetWindowTextW(A.btn_hot_stop, text);
  InvalidateRect(id == ID_HOT_START ? A.btn_hot_start : A.btn_hot_stop, NULL, TRUE);
}

static void restore_hotkey(int which, int id) {
  apply_hotkey(which,
      which == 1 ? A.hot_start_mods : A.hot_stop_mods,
      which == 1 ? A.hot_start_vk : A.hot_stop_vk);
  set_hot_label(id, which == 1 ? A.hot_start_label : A.hot_stop_label);
}

static void finish_capture(void) {
  A.capture = 0;
  refresh_hotkey_labels();
  SetFocus(A.text);
}

static void commit_hotkey(int id, UINT vk) {
  int which = id == ID_HOT_START ? 1 : 2;
  UINT old_mods = which == 1 ? A.hot_start_mods : A.hot_stop_mods;
  UINT old_vk = which == 1 ? A.hot_start_vk : A.hot_stop_vk;
  UINT mods = 0;
  UINT conflict_mods = which == 1 ? A.hot_stop_mods : A.hot_start_mods;
  UINT conflict_vk = which == 1 ? A.hot_stop_vk : A.hot_start_vk;
  wchar_t label[64], msg[128], old_label[64];

  UnregisterHotKey(A.hwnd, which);

  if (GetAsyncKeyState(VK_CONTROL) & 0x8000) mods |= MOD_CONTROL;
  if (GetAsyncKeyState(VK_SHIFT) & 0x8000) mods |= MOD_SHIFT;
  if (GetAsyncKeyState(VK_MENU) & 0x8000) mods |= MOD_ALT;

  if (vk == VK_CONTROL || vk == VK_SHIFT || vk == VK_MENU || vk == VK_LWIN || vk == VK_RWIN) {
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
  if (vk == conflict_vk && mods == conflict_mods) {
    restore_hotkey(which, id);
    set_status(L"That key is already used for the other action.", TONE_WARN);
    finish_capture();
    return;
  }
  if (!RegisterHotKey(A.hwnd, which, mods | MOD_NOREPEAT, vk)) {
    restore_hotkey(which, id);
    set_status(L"Windows would not register that hotkey.", TONE_WARN);
    finish_capture();
    return;
  }

  if (which == 1) { A.hot_start_mods = mods; A.hot_start_vk = vk; A.hot_start_ok = TRUE; }
  else { A.hot_stop_mods = mods; A.hot_stop_vk = vk; A.hot_stop_ok = TRUE; }
  key_name(mods, vk, label, 64);
  key_name(old_mods, old_vk, old_label, 64);
  if (which == 1) StringCchCopyW(A.hot_start_label, 64, label);
  else StringCchCopyW(A.hot_stop_label, 64, label);
  set_hot_label(id, label);
  StringCchPrintfW(msg, 128, L"%s changed from %s to %s.",
      which == 1 ? L"Start" : L"Stop", old_label, label);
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
      A.hot_start_vk = VK_F8;
      A.hot_stop_vk = VK_F9;
      A.state_tone = TONE_MUTED;
      StringCchCopyW(A.state, 48, L"Idle");

      init_brushes();
      init_fonts();
      create_controls(hwnd);
      load_settings();

      BOOL dark = TRUE;
      DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
      DwmSetWindowAttribute(hwnd, 19, &dark, sizeof(dark));
      int corner = 2;
      DwmSetWindowAttribute(hwnd, 33, &corner, sizeof(corner));

      layout();
      if (!A.hot_start_ok || !A.hot_stop_ok)
        set_status(L"A hotkey is unavailable. Click a hotkey button to change it.", TONE_WARN);

      SetTimer(hwnd, 1, 1000, NULL);
      A.update_stop = CreateEventW(NULL, TRUE, FALSE, NULL);
      A.update_thread = CreateThread(NULL, 0, update_thread, NULL, 0, NULL);
      SetFocus(A.text);
      break;
    }
    case WM_SIZE:
      if (A.dpi) layout();
      break;
    case WM_GETMINMAXINFO: {
      MINMAXINFO *mmi = (MINMAXINFO *)lParam;
      RECT wa;
      work_area(&wa);
      mmi->ptMinTrackSize.x = clamp_i(S(460), 320, wa.right - wa.left);
      mmi->ptMinTrackSize.y = clamp_i(S(360), 240, wa.bottom - wa.top);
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
    case WM_PAINT: {
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      RECT rc;
      GetClientRect(hwnd, &rc);
      if (rc.right > 0 && rc.bottom > 0) {
        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
        HGDIOBJ old = SelectObject(mem, bmp);
        paint(mem, rc);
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
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORSTATIC: {
      HDC dc = (HDC)wParam;
      HWND ctl = (HWND)lParam;
      BOOL enabled = IsWindowEnabled(ctl);
      BOOL editor = ctl == A.text;
      BOOL dimmed = ctl == A.edit_loops && A.inf_opt;
      SetTextColor(dc, enabled ? CLR_TEXT : CLR_FAINT);
      SetBkColor(dc, editor ? CLR_EDIT : (dimmed ? CLR_PANEL : CLR_BG));
      return (LRESULT)(editor ? A.b_edit : (dimmed ? A.b_panel : A.b_bg));
    }
    case WM_DRAWITEM:
      draw_item((LPDRAWITEMSTRUCT)lParam);
      return TRUE;
    case WM_COMMAND: {
      int id = LOWORD(wParam);
      int code = HIWORD(wParam);
      if (id == ID_TEXT && (code == EN_CHANGE || code == EN_VSCROLL)) { update_count(); break; }
      if (id == ID_LOOPS && code == EN_CHANGE) {
        wchar_t buf[16];
        if (A.syncing_loops) break;
        GetWindowTextW(A.edit_loops, buf, 16);
        if (!buf[0]) {
          set_status(L"Enter a loop count.", TONE_WARN);
          break;
        }
        int v = _wtoi(buf);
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
        }
        sync_loops_status();
        break;
      }
      if (code != BN_CLICKED) break;
      switch (id) {
        case ID_INF: {
          set_infinite(!A.inf_opt, TRUE);
          sync_loops_status();
          break;
        }
        case ID_UNIT:
          open_unit_popup();
          break;
        case ID_HOT_START:
        case ID_HOT_STOP: {
          A.capture = id;
          SetFocus(hwnd);
          set_hot_label(id, L"Press a key...");
          set_status(L"Press the new key combination, or Esc to cancel.", TONE_MUTED);
          break;
        }
        case ID_PASTE: {
          wchar_t *text = clip_get();
          if (text) {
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
          if (GetWindowTextLengthW(A.text) == 0) {
            set_status(L"Editor is already empty.", TONE_MUTED);
            break;
          }
          if (confirm_clear(hwnd)) {
            SetWindowTextW(A.text, L"");
            set_status(L"Cleared.", TONE_MUTED);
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
            SetWindowTextW(A.text, text);
            free(text);
            set_status(L"Text loaded from a .txt file.", TONE_OK);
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
        restore_hotkey(id == ID_HOT_START ? 1 : 2, id);
        set_status(L"Hotkey change cancelled.", TONE_MUTED);
        finish_capture();
        return 0;
      }
      if (vk == VK_SHIFT || vk == VK_CONTROL || vk == VK_MENU) return 0;
      commit_hotkey(A.capture, vk);
      return 0;
    }
    case WM_SETFOCUS:
      if (!A.running && !A.capture && !focus_to_unit) SetFocus(A.text);
      break;
    case WM_HOTKEY:
      if (confirm_active) break;
      if (wParam == 1) start_typing();
      else if (wParam == 2) stop_typing();
      break;
    case WM_APP_PROGRESS:
      A.typed = (int)lParam;
      if (A.finite) {
        A.progress_pos = clamp_i((int)wParam, 0, 100);
        InvalidateRect(A.progress, NULL, FALSE);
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
      if (!A.running) maybe_apply_update();
      break;
    case WM_TIMER:
      if (wParam == 1) {
        maybe_apply_update();
        if (cleanup_ticks > 0) {
          if (cleanup_update_files()) cleanup_ticks = 0;
          else cleanup_ticks--;
        }
      } else if (wParam == 2 && A.progress_marquee) {
        InvalidateRect(A.progress, NULL, FALSE);
      }
      break;
    case WM_CLOSE:
      KillTimer(hwnd, 1);
      KillTimer(hwnd, 2);
      close_unit_popup();
      if (A.update_stop) SetEvent(A.update_stop);
      if (A.running) {
        SetEvent(A.stop);
        if (A.thread) WaitForSingleObject(A.thread, 1000);
      }
      save_settings();
      UnregisterHotKey(hwnd, 1);
      UnregisterHotKey(hwnd, 2);
      DestroyWindow(hwnd);
      break;
    case WM_DESTROY: {
      if (A.thread) CloseHandle(A.thread);
      if (A.stop) CloseHandle(A.stop);
      if (A.update_thread) CloseHandle(A.update_thread);
      if (A.update_stop) CloseHandle(A.update_stop);
      if (A.tooltip && IsWindow(A.tooltip)) DestroyWindow(A.tooltip);
      free(A.update_path);
      HBRUSH brushes[] = { A.b_bg, A.b_panel, A.b_panel2, A.b_edit, A.b_accent,
                           A.b_accent_soft, A.b_accent_press, A.b_danger_bg, A.b_chip };
      for (int i = 0; i < 9; i++) DeleteObject(brushes[i]);
      HFONT fonts[] = { A.f_title, A.f_sub, A.f_body, A.f_chip, A.f_button, A.f_mono };
      for (int i = 0; i < 6; i++) DeleteObject(fonts[i]);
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
      CW_USEDEFAULT, CW_USEDEFAULT, 780, 700, NULL, NULL, inst, NULL);
  if (!hwnd) return 1;

  ShowWindow(hwnd, show);
  UpdateWindow(hwnd);

  MSG msg;
  while (GetMessageW(&msg, NULL, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  return (int)msg.wParam;
}
