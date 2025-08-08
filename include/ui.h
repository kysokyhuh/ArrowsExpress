#ifndef UI_H
#define UI_H
#define UI_RESET "\x1b[0m"
#define UI_DIM   "\x1b[2m"
#define UI_BOLD  "\x1b[1m"
#define UI_CYAN  "\x1b[36m"
#define UI_GREEN "\x1b[32m"
#define UI_YELLOW "\x1b[33m"
#define UI_RED   "\x1b[31m"
#define UI_GRAY  "\x1b[90m"

void ui_clear(void);
void ui_title(const char *title);
void ui_subtitle(const char *subtitle);
void ui_hr(void);
void ui_box(const char *heading);
void ui_pause(void);
int  ui_menu(const char *title, const char *items[], int n_items, int allow_zero);
void ui_info(const char *msg);
void ui_warn(const char *msg);
void ui_ok(const char *msg);
void ui_note(const char *msg);
int  ui_prompt_str(const char *label, char *out, int outsz);
int  ui_prompt_int(const char *label, int *out);
#endif
