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

#define APP_NAME      L"Blurt"
#define APP_VERSION   L"v1.1.0"
#define CLASS_NAME    L"BlurtWindow"
#define WM_APP_PROGRESS (WM_APP + 1)
#define WM_APP_DONE     (WM_APP + 2)
#define WM_APP_ERROR    (WM_APP + 3)
#define WM_APP_UPDATE   (WM_APP + 4)

enum { ID_TEXT = 100, ID_PASTE, ID_COPY, ID_CLEAR, ID_LOOPS, ID_GAP,
       ID_INF, ID_EXPORT, ID_IMPORT, ID_START, ID_STOP, ID_PROGRESS };
enum { TONE_MUTED, TONE_OK, TONE_WARN, TONE_ERROR, TONE_BUSY };

static const COLORREF CLR_BG      = RGB(13, 15, 20);
static const COLORREF CLR_PANEL   = RGB(20, 24, 33);
static const COLORREF CLR_PANEL2  = RGB(27, 32, 43);
static const COLORREF CLR_BORDER  = RGB(37, 43, 56);
static const COLORREF CLR_TEXT    = RGB(233, 237, 245);
static const COLORREF CLR_MUTED   = RGB(140, 149, 168);
static const COLORREF CLR_FAINT   = RGB(95, 103, 121);
static const COLORREF CLR_ACCENT  = RGB(91, 140, 255);
static const COLORREF CLR_ACCENT_PRESS = RGB(70, 112, 214);
static const COLORREF CLR_BAR_BG  = RGB(18, 22, 30);
static const COLORREF CLR_DARK    = RGB(8, 16, 31);
static const COLORREF CLR_DANGER  = RGB(255, 107, 120);
static const COLORREF CLR_DANGER_BG = RGB(43, 26, 32);
static const COLORREF CLR_OK      = RGB(61, 220, 151);
static const COLORREF CLR_WARN    = RGB(255, 192, 106);

typedef struct {
  HWND hwnd, text, edit_loops, edit_gap, chk_inf;
  HWND btn_start, btn_stop, btn_paste, btn_copy, btn_clear, btn_export, btn_import, progress;
  HFONT f_title, f_sub, f_chip, f_body, f_button, f_mono;
  HBRUSH b_bg, b_panel, b_panel2, b_accent, b_accent_press, b_danger_bg, b_chip;
  RECT rc_text, rc_card, rc_toolbar, rc_status, rc_loops, rc_gap, rc_progress;
  int dpi, chars, words, typed, hot_start, hot_stop;
  wchar_t status[256], pill[48];
  int status_tone, pill_tone;
  HWND prev;
  HWINEVENTHOOK hook;
  HANDLE thread, stop;
  ULONGLONG run_start;
  BOOL running, finite;
  BOOL inf_opt;
  HANDLE update_thread, update_stop;
  wchar_t *update_path;
  volatile BOOL update_ready;
} App;

static void maybe_apply_update(void);

static App A;

static int S(int v) { return MulDiv(v, A.dpi, 96); }

static HFONT make_font(int pt, int weight) {
  return CreateFontW(-MulDiv(pt, A.dpi, 72), 0, 0, 0, weight, 0, 0, 0,
      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
      CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
}

static void fill_rect(HDC dc, RECT r, HBRUSH b) { FillRect(dc, &r, b); }

static void round_fill(HDC dc, RECT r, int rad, HBRUSH b) {
  HGDIOBJ ob = SelectObject(dc, b);
  HGDIOBJ op = SelectObject(dc, GetStockObject(NULL_PEN));
  RoundRect(dc, r.left, r.top, r.right, r.bottom, rad * 2, rad * 2);
  SelectObject(dc, op);
  SelectObject(dc, ob);
}

static void round_frame(HDC dc, RECT r, int rad, COLORREF color) {
  HPEN pen = CreatePen(PS_SOLID, 1, color);
  HGDIOBJ op = SelectObject(dc, pen);
  HGDIOBJ ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
  RoundRect(dc, r.left, r.top, r.right, r.bottom, rad * 2, rad * 2);
  SelectObject(dc, ob);
  SelectObject(dc, op);
  DeleteObject(pen);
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

/* ---------- settings ---------- */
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

/* ---------- typing engine ---------- */
typedef struct {
  wchar_t *text;
  int len, loops, gap, handoff;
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
  PostMessageW(A.hwnd, WM_APP_ERROR, 0, (LPARAM)copy);
}

static DWORD WINAPI typing_thread(LPVOID param) {
  Run *r = (Run *)param;
  ULONGLONG last = 0;
  int passes = 0, typed = 0, total = 0, status = 0;
  int percent = 0;

  /* normalise CRLF -> LF and lone CR -> LF */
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

  if (r->handoff) Sleep(r->handoff);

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
      /* Each pass starts on its own line. */
      n += char_events(L'\n', batch + n);
      if (n > 0 && SendInput(n, batch, sizeof(INPUT)) != (UINT)n) {
        post_error(L"Windows blocked the keystrokes. Run Blurt as administrator if the target is elevated.");
        status = 2;
        break;
      }
      percent = total > 0 ? (int)((long long)typed * 100 / total) : 0;
      post_progress(percent, typed, &last);
      if (r->gap > 0) {
        if (WaitForSingleObject(r->stop, (DWORD)r->gap) == WAIT_OBJECT_0) break;
      }
    }
  }

  if (WaitForSingleObject(r->stop, 0) == WAIT_OBJECT_0 && status == 0) status = 1;
  PostMessageW(A.hwnd, WM_APP_PROGRESS, (WPARAM)percent, (LPARAM)typed);
  PostMessageW(A.hwnd, WM_APP_DONE, (WPARAM)passes, (LPARAM)status);
  free(r->text);
  free(r);
  return 0;
}

/* ---------- foreground tracking ---------- */
static void CALLBACK fg_proc(HWINEVENTHOOK hook, DWORD event, HWND hwnd,
    LONG idObject, LONG idChild, DWORD thread, DWORD time) {
  (void)hook; (void)event; (void)thread; (void)time;
  if (idObject == OBJID_WINDOW && idChild == CHILDID_SELF && hwnd)
    A.prev = hwnd;
}

/* ---------- ui state ---------- */
static void set_status(const wchar_t *text, int tone) {
  StringCchCopyW(A.status, 256, text);
  A.status_tone = tone;
  InvalidateRect(A.hwnd, &A.rc_status, FALSE);
}

static void set_pill(const wchar_t *text, int tone) {
  StringCchCopyW(A.pill, 48, text);
  A.pill_tone = tone;
  InvalidateRect(A.hwnd, NULL, FALSE);
}

/* Owner-drawn buttons do not keep a native check state, so track it here. */
static BOOL is_checked(HWND h) {
  return h == A.chk_inf ? A.inf_opt : FALSE;
}

static void set_checked(HWND h, BOOL on) {
  if (h == A.chk_inf) A.inf_opt = on;
  InvalidateRect(h, NULL, TRUE);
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
  free(buf);
  A.chars = len;
  A.words = words;
  InvalidateRect(A.hwnd, &A.rc_toolbar, FALSE);
}

/* ---------- resources ---------- */
static void init_brushes(void) {
  A.b_bg = CreateSolidBrush(CLR_BG);
  A.b_panel = CreateSolidBrush(CLR_PANEL);
  A.b_panel2 = CreateSolidBrush(CLR_PANEL2);
  A.b_accent = CreateSolidBrush(CLR_ACCENT);
  A.b_accent_press = CreateSolidBrush(CLR_ACCENT_PRESS);
  A.b_danger_bg = CreateSolidBrush(CLR_DANGER_BG);
  A.b_chip = CreateSolidBrush(RGB(29, 41, 66));
}

static void init_fonts(void) {
  A.f_title = make_font(22, FW_BOLD);
  A.f_sub = make_font(9, FW_NORMAL);
  A.f_body = make_font(10, FW_NORMAL);
  A.f_chip = make_font(8, FW_BOLD);
  A.f_button = make_font(11, FW_BOLD);
  A.f_mono = CreateFontW(-MulDiv(10, A.dpi, 72), 0, 0, 0, FW_NORMAL, 0, 0, 0,
      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
      CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
}

static void apply_fonts(void) {
  SendMessageW(A.text, WM_SETFONT, (WPARAM)A.f_mono, TRUE);
  SendMessageW(A.edit_loops, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.edit_gap, WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.chk_inf, WM_SETFONT, (WPARAM)A.f_sub, TRUE);
  HWND smalls[5] = { A.btn_paste, A.btn_copy, A.btn_clear, A.btn_export, A.btn_import };
  for (int i = 0; i < 5; i++) SendMessageW(smalls[i], WM_SETFONT, (WPARAM)A.f_body, TRUE);
  SendMessageW(A.btn_start, WM_SETFONT, (WPARAM)A.f_button, TRUE);
  SendMessageW(A.btn_stop, WM_SETFONT, (WPARAM)A.f_button, TRUE);
}

static HBRUSH brush_bg(void) { return A.b_bg; }

static void center_window(HWND hwnd) {
  RECT wa;
  SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
  int w = S(780), h = S(740);
  int x = wa.left + (wa.right - wa.left - w) / 2;
  int y = wa.top + (wa.bottom - wa.top - h) / 2;
  SetWindowPos(hwnd, NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
}

/* ---------- controls ---------- */
static void create_controls(HWND hwnd) {
  HINSTANCE inst = GetModuleHandleW(NULL);

  A.text = CreateWindowExW(0, L"EDIT", NULL,
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_MULTILINE | ES_AUTOVSCROLL |
      ES_WANTRETURN | WS_VSCROLL,
      0, 0, 10, 10, hwnd, (HMENU)ID_TEXT, inst, NULL);
  SendMessageW(A.text, EM_SETLIMITTEXT, 0x7FFFFFFE, 0);
  SetWindowTheme(A.text, L"DarkMode_Explorer", NULL);

  A.edit_loops = CreateWindowExW(0, L"EDIT", L"1",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER | ES_CENTER,
      0, 0, 10, 10, hwnd, (HMENU)ID_LOOPS, inst, NULL);
  A.edit_gap = CreateWindowExW(0, L"EDIT", L"0",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER | ES_CENTER,
      0, 0, 10, 10, hwnd, (HMENU)ID_GAP, inst, NULL);

  A.chk_inf = CreateWindowExW(0, L"BUTTON", L"\u221E",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_INF, inst, NULL);

  A.btn_export = CreateWindowExW(0, L"BUTTON", L"Export",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_EXPORT, inst, NULL);
  A.btn_import = CreateWindowExW(0, L"BUTTON", L"Import",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_IMPORT, inst, NULL);
  A.btn_paste = CreateWindowExW(0, L"BUTTON", L"Paste",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_PASTE, inst, NULL);
  A.btn_copy = CreateWindowExW(0, L"BUTTON", L"Copy",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_COPY, inst, NULL);
  A.btn_clear = CreateWindowExW(0, L"BUTTON", L"Clear",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_CLEAR, inst, NULL);

  A.btn_start = CreateWindowExW(0, L"BUTTON", L"Blurt      F8",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_START, inst, NULL);
  A.btn_stop = CreateWindowExW(0, L"BUTTON", L"Stop   F9",
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
      0, 0, 10, 10, hwnd, (HMENU)ID_STOP, inst, NULL);

  A.progress = CreateWindowExW(0, PROGRESS_CLASSW, NULL,
      WS_CHILD | WS_VISIBLE | PBS_SMOOTH,
      0, 0, 10, 10, hwnd, (HMENU)ID_PROGRESS, inst, NULL);
  SetWindowTheme(A.progress, L"", L"");
  SendMessageW(A.progress, PBM_SETBARCOLOR, 0, CLR_ACCENT);
  SendMessageW(A.progress, PBM_SETBKCOLOR, 0, CLR_BAR_BG);

  apply_fonts();
}

/* ---------- layout ---------- */
static void layout(void) {
  RECT rc;
  GetClientRect(A.hwnd, &rc);
  int W = rc.right, H = rc.bottom;
  int m = S(22);
  int full = W - 2 * m;
  int btn_h = S(44), status_h = S(18), prog_h = S(7), card_h = S(56);
  int small_w = S(56), small_h = S(26);

  int btn_y = H - S(18) - btn_h;
  int status_y = btn_y - S(10) - status_h;
  int prog_y = status_y - S(8) - prog_h;
  int card_y = prog_y - S(14) - card_h;
  int toolbar_y = card_y - S(10) - small_h;
  int text_y = S(84);
  int text_h = toolbar_y - S(8) - text_y;
  if (text_h < S(90)) text_h = S(90);

  A.rc_text.left = m; A.rc_text.top = text_y;
  A.rc_text.right = m + full; A.rc_text.bottom = text_y + text_h;
  MoveWindow(A.text, m + 1, text_y + 1, full - 2, text_h - 2, TRUE);
  RECT fmt = { S(10), S(8), full - 2 - S(10), text_h - 2 - S(8) };
  SendMessageW(A.text, EM_SETRECTNP, 0, (LPARAM)&fmt);

  A.rc_toolbar.left = m; A.rc_toolbar.top = toolbar_y;
  A.rc_toolbar.right = m + full; A.rc_toolbar.bottom = toolbar_y + small_h;
  int x = m + full;
  MoveWindow(A.btn_clear, x - small_w, toolbar_y, small_w, small_h, TRUE); x -= small_w + S(6);
  MoveWindow(A.btn_copy, x - small_w, toolbar_y, small_w, small_h, TRUE); x -= small_w + S(6);
  MoveWindow(A.btn_paste, x - small_w, toolbar_y, small_w, small_h, TRUE); x -= small_w + S(6);
  MoveWindow(A.btn_import, x - small_w, toolbar_y, small_w, small_h, TRUE); x -= small_w + S(6);
  MoveWindow(A.btn_export, x - small_w, toolbar_y, small_w, small_h, TRUE);

  A.rc_card.left = m; A.rc_card.top = card_y;
  A.rc_card.right = m + full; A.rc_card.bottom = card_y + card_h;
  int pad = S(14);
  A.rc_loops.left = m + pad; A.rc_loops.top = card_y + S(30);
  A.rc_loops.right = A.rc_loops.left + S(54); A.rc_loops.bottom = A.rc_loops.top + S(24);
  A.rc_gap.left = A.rc_loops.right + S(72); A.rc_gap.top = A.rc_loops.top;
  A.rc_gap.right = A.rc_gap.left + S(54); A.rc_gap.bottom = A.rc_loops.bottom;

  MoveWindow(A.edit_loops, A.rc_loops.left + 1, A.rc_loops.top + 1,
      A.rc_loops.right - A.rc_loops.left - 2, A.rc_loops.bottom - A.rc_loops.top - 2, TRUE);
  MoveWindow(A.edit_gap, A.rc_gap.left + 1, A.rc_gap.top + 1,
      A.rc_gap.right - A.rc_gap.left - 2, A.rc_gap.bottom - A.rc_gap.top - 2, TRUE);
  MoveWindow(A.chk_inf, A.rc_loops.right + S(8), card_y + S(22), S(44), S(26), TRUE);

  A.rc_progress.left = m; A.rc_progress.top = prog_y;
  A.rc_progress.right = m + full; A.rc_progress.bottom = prog_y + prog_h;
  MoveWindow(A.progress, m, prog_y, full, prog_h, TRUE);

  A.rc_status.left = m; A.rc_status.top = status_y;
  A.rc_status.right = m + full; A.rc_status.bottom = status_y + status_h;

  int stop_w = S(112);
  MoveWindow(A.btn_stop, W - m - stop_w, btn_y, stop_w, btn_h, TRUE);
  MoveWindow(A.btn_start, m, btn_y, full - stop_w - S(10), btn_h, TRUE);

  InvalidateRect(A.hwnd, NULL, FALSE);
}

/* ---------- painting ---------- */
static void paint(HDC dc, RECT client) {
  int m = S(22), W = client.right;
  fill_rect(dc, client, brush_bg());

  RECT r = { m, S(10), W - m, S(48) };
  draw_str(dc, APP_NAME, r, A.f_title, CLR_TEXT, DT_LEFT | DT_TOP | DT_SINGLELINE);

  int pw = text_w(dc, A.f_chip, A.pill) + S(22);
  RECT pr = { W - m - pw, S(20), W - m, S(44) };
  round_fill(dc, pr, S(11), A.b_panel);
  draw_str(dc, A.pill, pr, A.f_chip, tone_color(A.pill_tone),
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);

  int cy = S(54), ch = S(20), cx = m;
  int w1 = text_w(dc, A.f_chip, L"F8  blurt") + S(16);
  RECT chip = { cx, cy, cx + w1, cy + ch };
  round_fill(dc, chip, S(4), A.b_chip);
  draw_str(dc, L"F8  blurt", chip, A.f_chip, CLR_ACCENT,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
  cx += w1 + S(6);
  int w2 = text_w(dc, A.f_chip, L"F9  stop") + S(16);
  chip = (RECT){ cx, cy, cx + w2, cy + ch };
  round_fill(dc, chip, S(4), A.b_panel2);
  draw_str(dc, L"F9  stop", chip, A.f_chip, CLR_MUTED,
      DT_CENTER | DT_VCENTER | DT_SINGLELINE);

  fill_rect(dc, A.rc_text, (GetFocus() == A.text) ? A.b_accent : A.b_panel2);
  round_fill(dc, A.rc_card, S(8), A.b_panel);
  round_frame(dc, A.rc_card, S(8), CLR_BORDER);

  RECT lr = { A.rc_card.left + S(14), A.rc_card.top + S(9), 0, 0 };
  lr.right = lr.left + S(60); lr.bottom = lr.top + S(14);
  draw_str(dc, L"Loops", lr, A.f_sub, CLR_FAINT, DT_LEFT | DT_TOP | DT_SINGLELINE);
  lr.left = A.rc_gap.left; lr.right = lr.left + S(80);
  draw_str(dc, L"Gap (ms)", lr, A.f_sub, CLR_FAINT, DT_LEFT | DT_TOP | DT_SINGLELINE);

  round_fill(dc, A.rc_loops, S(4), A.b_panel2);
  round_frame(dc, A.rc_loops, S(4), CLR_BORDER);
  round_fill(dc, A.rc_gap, S(4), A.b_panel2);
  round_frame(dc, A.rc_gap, S(4), CLR_BORDER);

  wchar_t c1[32], c2[32];
  fmt_int(A.chars, c1, 32);
  fmt_int(A.words, c2, 32);
  wchar_t count[96];
  StringCchPrintfW(count, 96, L"%s chars \u00b7 %s words", c1, c2);
  RECT tr = A.rc_toolbar;
  tr.right = A.rc_toolbar.right - S(320);
  draw_str(dc, count, tr, A.f_sub, CLR_FAINT, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

  draw_str(dc, A.status, A.rc_status, A.f_sub, tone_color(A.status_tone),
      DT_LEFT | DT_TOP | DT_SINGLELINE);
}

/* ---------- owner draw ---------- */
static void draw_item(LPDRAWITEMSTRUCT d) {
  HDC dc = d->hDC;
  BOOL disabled = (d->itemState & ODS_DISABLED) != 0;
  BOOL pressed = (d->itemState & ODS_SELECTED) != 0;

  if (d->CtlID == ID_INF) {
    fill_rect(dc, d->rcItem, A.b_panel);
    int box = S(15);
    RECT b = { d->rcItem.left + S(1), d->rcItem.top + (d->rcItem.bottom - d->rcItem.top - box) / 2, 0, 0 };
    b.right = b.left + box;
    b.bottom = b.top + box;
    BOOL on = is_checked(d->hwndItem);
    if (on) {
      round_fill(dc, b, S(3), A.b_accent);
      HPEN pen = CreatePen(PS_SOLID, S(2), CLR_DARK);
      HGDIOBJ op = SelectObject(dc, pen);
      MoveToEx(dc, b.left + S(3), b.top + S(7), NULL);
      LineTo(dc, b.left + S(6), b.top + S(10));
      LineTo(dc, b.left + S(11), b.top + S(4));
      SelectObject(dc, op);
      DeleteObject(pen);
    } else {
      round_fill(dc, b, S(3), A.b_panel2);
      round_frame(dc, b, S(3), CLR_BORDER);
    }
    wchar_t label[128];
    GetWindowTextW(d->hwndItem, label, 128);
    RECT tr = { b.right + S(7), d->rcItem.top, d->rcItem.right, d->rcItem.bottom };
    draw_str(dc, label, tr, A.f_sub, CLR_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    return;
  }

  wchar_t label[64];
  GetWindowTextW(d->hwndItem, label, 64);
  HBRUSH bg = A.b_panel2;
  COLORREF fg = disabled ? CLR_FAINT : CLR_TEXT;
  if (d->CtlID == ID_START) {
    bg = disabled ? A.b_panel2 : (pressed ? A.b_accent_press : A.b_accent);
    fg = disabled ? CLR_FAINT : CLR_DARK;
  } else if (d->CtlID == ID_STOP) {
    bg = disabled ? A.b_panel : (pressed ? A.b_panel : A.b_panel2);
    fg = disabled ? CLR_FAINT : CLR_TEXT;
  } else {
    bg = pressed ? A.b_panel2 : A.b_panel;
    fg = disabled ? CLR_FAINT : CLR_MUTED;
  }
  fill_rect(dc, d->rcItem, A.b_bg);
  round_fill(dc, d->rcItem, S(6), bg);
  HFONT font = (d->CtlID == ID_START || d->CtlID == ID_STOP) ? A.f_button : A.f_body;
  draw_str(dc, label, d->rcItem, font, fg, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

/* ---------- settings ---------- */
static wchar_t *window_text(HWND h) {
  int len = GetWindowTextLengthW(h);
  wchar_t *buf = malloc((len + 1) * sizeof(wchar_t));
  if (!buf) return NULL;
  GetWindowTextW(h, buf, len + 1);
  return buf;
}

static void load_settings(void) {
  wchar_t ini[MAX_PATH], txt[MAX_PATH], buf[32];
  config_path(ini, MAX_PATH, L"settings.ini");
  config_path(txt, MAX_PATH, L"last.txt");

  int loops = (int)GetPrivateProfileIntW(L"ui", L"loops", 1, ini);
  if (loops < 0) loops = 0;
  StringCchPrintfW(buf, 32, L"%d", loops);
  SetWindowTextW(A.edit_loops, buf);
  StringCchPrintfW(buf, 32, L"%d", (int)GetPrivateProfileIntW(L"ui", L"gap", 0, ini));
  SetWindowTextW(A.edit_gap, buf);
  set_checked(A.chk_inf, loops == 0 || GetPrivateProfileIntW(L"ui", L"infinite", 0, ini) != 0);
  EnableWindow(A.edit_loops, !is_checked(A.chk_inf));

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
  if (w >= S(680) && h >= S(600)) {
    RECT r = { x, y, x + w, y + h };
    if (MonitorFromRect(&r, MONITOR_DEFAULTTONULL)) {
      SetWindowPos(A.hwnd, NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
      return;
    }
  }
  center_window(A.hwnd);
}

static void save_settings(void) {
  wchar_t ini[MAX_PATH], txt[MAX_PATH], buf[32];
  config_path(ini, MAX_PATH, L"settings.ini");
  config_path(txt, MAX_PATH, L"last.txt");

  GetWindowTextW(A.edit_loops, buf, 32);
  WritePrivateProfileStringW(L"ui", L"loops", buf, ini);
  GetWindowTextW(A.edit_gap, buf, 32);
  WritePrivateProfileStringW(L"ui", L"gap", buf, ini);
  WritePrivateProfileStringW(L"ui", L"infinite", is_checked(A.chk_inf) ? L"1" : L"0", ini);

  WINDOWPLACEMENT wp;
  ZeroMemory(&wp, sizeof(wp));
  wp.length = sizeof(wp);
  GetWindowPlacement(A.hwnd, &wp);
  RECT r = wp.rcNormalPosition;
  int vals[4] = { r.left, r.top, r.right - r.left, r.bottom - r.top };
  const wchar_t *keys[4] = { L"x", L"y", L"w", L"h" };
  for (int i = 0; i < 4; i++) {
    StringCchPrintfW(buf, 32, L"%d", vals[i]);
    WritePrivateProfileStringW(L"ui", keys[i], buf, ini);
  }

  wchar_t *text = window_text(A.text);
  if (text) {
    file_write_utf8(txt, text);
    free(text);
  }
}

/* ---------- actions ---------- */
static int read_int(HWND h, int fallback, int lo, int hi) {
  wchar_t buf[16];
  GetWindowTextW(h, buf, 16);
  if (!buf[0]) return fallback;
  int v = _wtoi(buf);
  if (v < lo) v = lo;
  if (v > hi) v = hi;
  return v;
}

static BOOL is_our_window(HWND h) {
  return h && GetAncestor(h, GA_ROOT) == A.hwnd;
}

static void stop_typing(void) {
  if (!A.running) return;
  SetEvent(A.stop);
  set_status(L"Stopping...", TONE_WARN);
}

static void start_typing(BOOL via_button) {
  if (A.running) { set_status(L"Already blurting.", TONE_MUTED); return; }

  int len = GetWindowTextLengthW(A.text);
  BOOL has = FALSE;
  wchar_t *raw = NULL;
  if (len > 0) {
    raw = malloc((len + 1) * sizeof(wchar_t));
    if (raw) {
      GetWindowTextW(A.text, raw, len + 1);
      for (int i = 0; i < len; i++) if (!iswspace(raw[i])) { has = TRUE; break; }
    }
  }
  if (!raw || !has) {
    free(raw);
    set_status(L"Nothing to type yet - paste or write something first.", TONE_WARN);
    SetFocus(A.text);
    return;
  }

  int handoff = 0;
  if (via_button) {
    if (!A.prev) {
      free(raw);
      set_status(L"Focus the target window, then press F8.", TONE_WARN);
      return;
    }
    if (!SetForegroundWindow(A.prev)) {
      free(raw);
      set_status(L"Could not switch back to the last window. Use F8.", TONE_WARN);
      return;
    }
    handoff = 120;
  } else if (is_our_window(GetForegroundWindow())) {
    free(raw);
    set_status(L"Focus the target window first, then press F8.", TONE_WARN);
    return;
  }

  Run *run = malloc(sizeof(Run));
  if (!run) { free(raw); return; }
  run->text = raw;
  run->len = len;
  run->loops = read_int(A.edit_loops, 1, 1, 9999);
  run->gap = read_int(A.edit_gap, 0, 0, 2000);
  run->handoff = handoff;
  run->infinite = is_checked(A.chk_inf);
  run->stop = CreateEventW(NULL, TRUE, FALSE, NULL);
  if (!run->stop) { free(raw); free(run); return; }

  A.stop = run->stop;
  A.running = TRUE;
  A.finite = !run->infinite;
  A.typed = 0;
  A.run_start = GetTickCount64();
  A.thread = CreateThread(NULL, 0, typing_thread, run, 0, NULL);

  EnableWindow(A.btn_start, FALSE);
  EnableWindow(A.btn_stop, TRUE);
  SendMessageW(A.progress, PBM_SETMARQUEE, FALSE, 0);
  SendMessageW(A.progress, PBM_SETPOS, 0, 0);
  if (run->infinite) SendMessageW(A.progress, PBM_SETMARQUEE, TRUE, 30);
  set_pill(L"\u25CF Typing", TONE_BUSY);
  set_status(L"Blurting...", TONE_BUSY);
}

static void finish_run(int passes, int status) {
  ULONGLONG elapsed = GetTickCount64() - A.run_start;
  A.running = FALSE;
  SendMessageW(A.progress, PBM_SETMARQUEE, FALSE, 0);
  if (A.finite && status == 0) SendMessageW(A.progress, PBM_SETPOS, 100, 0);
  EnableWindow(A.btn_start, TRUE);
  EnableWindow(A.btn_stop, FALSE);

  if (status == 1) {
    wchar_t c[32], msg[128];
    fmt_int(A.typed, c, 32);
    StringCchPrintfW(msg, 128, L"Stopped after %s characters.", c);
    set_status(msg, TONE_WARN);
    set_pill(L"\u25CF Stopped", TONE_WARN);
  } else if (status == 0) {
    wchar_t chars[32], msg[160];
    fmt_int(A.typed, chars, 32);
    if (passes > 1) {
      wchar_t p[32];
      fmt_int(passes, p, 32);
      if (elapsed < 1) StringCchPrintfW(msg, 160, L"Done - %s passes instantly.", p);
      else StringCchPrintfW(msg, 160, L"Done - %s passes in %llu ms.", p, elapsed);
    } else {
      if (elapsed < 1) StringCchPrintfW(msg, 160, L"Done - %s chars instantly.", chars);
      else StringCchPrintfW(msg, 160, L"Done - %s chars in %llu ms.", chars, elapsed);
    }
    set_status(msg, TONE_OK);
    set_pill(L"\u25CF Done", TONE_OK);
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

static void rebuild_fonts(void) {
  HFONT t = A.f_title, s = A.f_sub, c = A.f_chip, b = A.f_body, u = A.f_button, m = A.f_mono;
  init_fonts();
  apply_fonts();
  DeleteObject(t); DeleteObject(s); DeleteObject(c);
  DeleteObject(b); DeleteObject(u); DeleteObject(m);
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
  if (n + 4 < cch) {
    StringCchCopyW(path + n, cch - (DWORD)n, L".txt");
  }
}

/* ---------- updater ---------- */
static wchar_t *json_string(const char *json, const char *key) {
  char keyq[128];
  const char *p = json, *q, *end;
  int len;
  wchar_t *out;
  if (strlen(key) + 4 > sizeof(keyq)) return NULL;
  StringCchPrintfA(keyq, sizeof(keyq), "\"%s\"", key);
  while ((p = strstr(p, keyq)) != NULL) {
    q = p + strlen(keyq);
    while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') q++;
    if (*q != ':') { p++; continue; }
    q++;
    while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') q++;
    if (*q != '"') { p++; continue; }
    q++;
    end = strchr(q, '"');
    if (!end) return NULL;
    len = (int)(end - q);
    out = malloc((len + 1) * sizeof(wchar_t));
    if (!out) return NULL;
    MultiByteToWideChar(CP_UTF8, 0, q, len, out, len);
    out[len] = 0;
    return out;
  }
  return NULL;
}

static wchar_t *asset_url(const char *json) {
  const char *p = json;
  for (;;) {
    wchar_t *name = json_string(p, "name");
    if (!name) return NULL;
    if (wcscmp(name, L"Blurt.exe") == 0) {
      free(name);
      return json_string(p, "browser_download_url");
    }
    free(name);
    p = strstr(p, "\"name\"");
    if (!p) return NULL;
    p += 6;
  }
}

static BOOL split_url(const wchar_t *url, wchar_t *host, DWORD hostcch, wchar_t *path, DWORD pathcch) {
  const wchar_t *p = wcsstr(url, L"://");
  const wchar_t *slash;
  size_t n;
  if (!p) return FALSE;
  p += 3;
  slash = wcschr(p, L'/');
  if (!slash) return FALSE;
  n = (size_t)(slash - p);
  if (n == 0 || n >= hostcch) return FALSE;
  if (FAILED(StringCchCopyNW(host, hostcch, p, n))) return FALSE;
  return SUCCEEDED(StringCchCopyW(path, pathcch, slash));
}

static char *http_get(const wchar_t *host, const wchar_t *path, DWORD *out_size) {
  HINTERNET sess, conn, req;
  DWORD status = 0, status_len = sizeof(status), cap = 8192, total = 0;
  DWORD redirect = WINHTTP_OPTION_REDIRECT_POLICY_ALWAYS;
  char *buf = malloc(cap);
  *out_size = 0;
  if (!buf) return NULL;

  sess = WinHttpOpen(L"Blurt-Updater/1.1", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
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
      L"User-Agent: Blurt-Updater\r\nAccept: application/vnd.github+json\r\n", (DWORD)-1,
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
    DWORD json_size = 0, exe_size = 0;
    char *json, *exe;
    wchar_t *tag, *url, host[256], path[MAX_PATH], temp[MAX_PATH], dest[MAX_PATH];
    HANDLE f;

    if (WaitForSingleObject(A.update_stop, 60000) == WAIT_OBJECT_0) break;

    json = http_get(L"api.github.com", L"/repos/nawaf49/blurt/releases/latest", &json_size);
    if (!json) continue;
    tag = json_string(json, "tag_name");
    if (!tag || wcscmp(tag, APP_VERSION) == 0) {
      free(tag); free(json); continue;
    }
    free(tag);
    url = asset_url(json);
    free(json);
    if (!url || !split_url(url, host, 256, path, MAX_PATH)) { free(url); continue; }
    free(url);

    exe = http_get(host, path, &exe_size);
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
      }
    }
    free(exe);
  }
  return 0;
}

static void maybe_apply_update(void) {
  wchar_t exe_path[MAX_PATH], temp[MAX_PATH], bat[MAX_PATH], line[1024], cmd[1024];
  wchar_t *src, *dst;
  char *ansi;
  int bytes;
  FILE *sf;
  STARTUPINFOW si;
  PROCESS_INFORMATION pi;

  if (!A.update_ready || A.running || !A.update_path) return;
  if (GetModuleFileNameW(NULL, exe_path, MAX_PATH) == 0) return;
  GetTempPathW(MAX_PATH, temp);
  StringCchPrintfW(bat, MAX_PATH, L"%sblurt_apply.bat", temp);
  src = A.update_path;
  dst = exe_path;

  StringCchPrintfW(line, 1024,
      L"@echo off\r\n"
      L":wait\r\n"
      L"tasklist /FI \"PID eq %lu\" | findstr /I /C:\"%lu\" >nul\r\n"
      L"if not errorlevel 1 (\r\n"
      L"  ping -n 2 127.0.0.1 >nul\r\n"
      L"  goto wait\r\n"
      L")\r\n"
      L"copy /Y \"%s\" \"%s\" >nul\r\n"
      L"del \"%s\" >nul\r\n"
      L"start \"\" \"%s\"\r\n"
      L"del \"%%~f0\"\r\n",
      (unsigned long)GetCurrentProcessId(), (unsigned long)GetCurrentProcessId(),
      src, dst, src, dst);

  if (_wfopen_s(&sf, bat, L"wb") != 0) return;
  bytes = WideCharToMultiByte(CP_ACP, 0, line, -1, NULL, 0, NULL, NULL);
  ansi = bytes > 0 ? malloc(bytes) : NULL;
  if (ansi && bytes > 0) {
    WideCharToMultiByte(CP_ACP, 0, line, -1, ansi, bytes, NULL, NULL);
    fwrite(ansi, 1, bytes - 1, sf);
  }
  free(ansi);
  fclose(sf);

  ZeroMemory(&si, sizeof(si));
  si.cb = sizeof(si);
  si.dwFlags = STARTF_USESHOWWINDOW;
  si.wShowWindow = SW_HIDE;
  ZeroMemory(&pi, sizeof(pi));
  StringCchPrintfW(cmd, 1024, L"cmd.exe /c \"%s\"", bat);
  if (!CreateProcessW(NULL, cmd, NULL, NULL, FALSE,
      CREATE_NO_WINDOW | DETACHED_PROCESS, NULL, NULL, &si, &pi)) {
    DeleteFileW(bat);
    return;
  }
  CloseHandle(pi.hThread);
  CloseHandle(pi.hProcess);

  A.update_ready = FALSE;
  free(A.update_path);
  A.update_path = NULL;
  PostMessageW(A.hwnd, WM_CLOSE, 0, 0);
}

/* ---------- window ---------- */
static LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  switch (msg) {
    case WM_CREATE: {
      A.hwnd = hwnd;
      A.dpi = GetDpiForWindow(hwnd);
      if (!A.dpi) A.dpi = 96;
      init_brushes();
      init_fonts();
      create_controls(hwnd);
      A.status_tone = TONE_MUTED;
      set_pill(L"\u25CF Ready", TONE_OK);
      load_settings();

      BOOL dark = TRUE;
      DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
      DwmSetWindowAttribute(hwnd, 19, &dark, sizeof(dark));
      int corner = 2;
      DwmSetWindowAttribute(hwnd, 33, &corner, sizeof(corner));

      A.hot_start = RegisterHotKey(hwnd, 1, MOD_NOREPEAT, VK_F8);
      A.hot_stop = RegisterHotKey(hwnd, 2, MOD_NOREPEAT, VK_F9);
      A.hook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
          NULL, fg_proc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);

      layout();
      if (!A.hot_start) set_status(L"F8 is already used by another app.", TONE_WARN);
      else if (!A.hot_stop) set_status(L"F9 is already used by another app.", TONE_WARN);
      else set_status(L"", TONE_MUTED);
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
      mmi->ptMinTrackSize.x = S(680);
      mmi->ptMinTrackSize.y = S(600);
      break;
    }
    case WM_DPICHANGED: {
      A.dpi = HIWORD(wParam);
      rebuild_fonts();
      RECT *r = (RECT *)lParam;
      SetWindowPos(hwnd, NULL, r->left, r->top, r->right - r->left,
          r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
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
      SetTextColor(dc, enabled ? CLR_TEXT : CLR_FAINT);
      SetBkColor(dc, CLR_PANEL2);
      return (LRESULT)A.b_panel2;
    }
    case WM_DRAWITEM:
      draw_item((LPDRAWITEMSTRUCT)lParam);
      return TRUE;
    case WM_COMMAND: {
      int id = LOWORD(wParam);
      int code = HIWORD(wParam);
      if (id == ID_TEXT && code == EN_CHANGE) { update_count(); break; }
      if (id == ID_LOOPS && code == EN_CHANGE) {
        wchar_t buf[16];
        GetWindowTextW(A.edit_loops, buf, 16);
        int v = buf[0] ? _wtoi(buf) : -1;
        if (v == 0 && !is_checked(A.chk_inf)) {
          set_checked(A.chk_inf, TRUE);
          EnableWindow(A.edit_loops, FALSE);
        } else if (v > 0 && is_checked(A.chk_inf)) {
          set_checked(A.chk_inf, FALSE);
          EnableWindow(A.edit_loops, TRUE);
        }
        break;
      }
      if (code != BN_CLICKED) break;
      switch (id) {
        case ID_INF:
          set_checked(A.chk_inf, !is_checked(A.chk_inf));
          EnableWindow(A.edit_loops, !is_checked(A.chk_inf));
          break;
        case ID_START:
          start_typing(TRUE);
          break;
        case ID_STOP:
          stop_typing();
          break;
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
          SetWindowTextW(A.text, L"");
          SetFocus(A.text);
          set_status(L"Cleared.", TONE_MUTED);
          break;
        case ID_EXPORT: {
          wchar_t path[MAX_PATH] = {0};
          if (!pick_txt(hwnd, TRUE, path, MAX_PATH)) break;
          ensure_txt_ext(path, MAX_PATH);
          wchar_t *text = window_text(A.text);
          if (text) {
            file_write_utf8(path, text);
            free(text);
            set_status(L"Exported to .txt", TONE_OK);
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
            set_status(L"Imported .txt", TONE_OK);
            SetFocus(A.text);
          } else {
            set_status(L"Could not read that file.", TONE_ERROR);
          }
          break;
        }
      }
      break;
    }
    case WM_SETFOCUS:
      if (!A.running) SetFocus(A.text);
      break;
    case WM_HOTKEY:
      if (wParam == 1) start_typing(FALSE);
      else if (wParam == 2) stop_typing();
      break;
    case WM_APP_PROGRESS:
      A.typed = (int)lParam;
      if (A.finite) SendMessageW(A.progress, PBM_SETPOS, (WPARAM)wParam, 0);
      break;
    case WM_APP_ERROR: {
      wchar_t *text = (wchar_t *)lParam;
      if (text) {
        set_status(text, TONE_ERROR);
        set_pill(L"\u25CF Error", TONE_ERROR);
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
      if (wParam == 1) maybe_apply_update();
      break;
    case WM_CLOSE:
      KillTimer(hwnd, 1);
      if (A.update_stop) SetEvent(A.update_stop);
      if (A.running) {
        SetEvent(A.stop);
        if (A.thread) WaitForSingleObject(A.thread, 1000);
      }
      save_settings();
      if (A.hook) UnhookWinEvent(A.hook);
      if (A.hot_start) UnregisterHotKey(hwnd, 1);
      if (A.hot_stop) UnregisterHotKey(hwnd, 2);
      DestroyWindow(hwnd);
      break;
    case WM_DESTROY: {
      if (A.thread) CloseHandle(A.thread);
      if (A.stop) CloseHandle(A.stop);
      if (A.update_thread) CloseHandle(A.update_thread);
      if (A.update_stop) CloseHandle(A.update_stop);
      free(A.update_path);
      HBRUSH brushes[] = { A.b_bg, A.b_panel, A.b_panel2, A.b_accent,
                           A.b_accent_press, A.b_danger_bg, A.b_chip };
      for (int i = 0; i < 7; i++) DeleteObject(brushes[i]);
      HFONT fonts[] = { A.f_title, A.f_sub, A.f_chip, A.f_body, A.f_button, A.f_mono };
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
      CW_USEDEFAULT, CW_USEDEFAULT, 780, 740, NULL, NULL, inst, NULL);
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
