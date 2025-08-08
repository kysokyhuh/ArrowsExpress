#include <stdio.h>
#include <string.h>
#include "ui.h"

/* ====== Basic styling helpers ====== */

void ui_clear(void) {
    /* Clear screen + move cursor home */
    printf("\x1b[2J\x1b[H");
    fflush(stdout);
}

void ui_title(const char *title) {
    ui_clear();
    printf(UI_CYAN "==================================================" UI_RESET "\n");
    printf(UI_BOLD "%s" UI_RESET "\n", title);
    printf(UI_CYAN "==================================================" UI_RESET "\n\n");
}

void ui_subtitle(const char *subtitle) {
    printf(UI_BOLD "%s" UI_RESET "\n\n", subtitle);
}

void ui_hr(void) {
    printf(UI_CYAN "--------------------------------------------------" UI_RESET "\n");
}

void ui_box(const char *heading) {
    printf(UI_GREEN "+------------------------------------------------+\n" UI_RESET);
    printf(UI_GREEN "| " UI_BOLD "%-46s" UI_RESET UI_GREEN "|\n" UI_RESET, heading);
    printf(UI_GREEN "+------------------------------------------------+" UI_RESET "\n");
}

void ui_pause(void) {
    int ch;
    printf("\n" UI_DIM "Press Enter to continue..." UI_RESET);
    fflush(stdout);
    /* flush any junk then wait for one Enter */
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    getchar();
}

/* ====== Notifications ====== */

void ui_info(const char *msg) { printf(UI_CYAN "i " UI_RESET "%s\n", msg); }
void ui_warn(const char *msg) { printf(UI_YELLOW "! " UI_RESET "%s\n", msg); }
void ui_ok(const char *msg)   { printf(UI_GREEN "✓ " UI_RESET "%s\n", msg);  }
void ui_note(const char *msg) { printf(UI_DIM "%s" UI_RESET "\n", msg);      }

/* ====== Menus & prompts ====== */

int ui_menu(const char *title, const char *items[], int n_items, int allow_zero) {
    int choice = -1, c;
    ui_title(title);
    for (int i = 0; i < n_items; i++) {
        printf(UI_YELLOW "[%d]" UI_RESET " %s\n", i + 1, items[i]);
    }
    if (allow_zero) printf(UI_YELLOW "[0]" UI_RESET " Back\n");
    ui_hr();
    printf("Enter choice: ");
    if (scanf("%d", &choice) != 1) choice = -1;
    while ((c = getchar()) != '\n' && c != EOF) {}
    return choice;
}

int ui_prompt_str(const char *label, char *out, int outsz) {
    int c;
    if (!out || outsz <= 1) return 0;
    printf("%s", label);
    /* read up to newline, keep spaces */
    if (scanf(" %[^'\n']%*c", out) != 1) {
        while ((c = getchar()) != '\n' && c != EOF) {}
        return 0;
    }
    out[outsz - 1] = '\0';
    return 1;
}

int ui_prompt_int(const char *label, int *out) {
    int c;
    printf("%s", label);
    if (scanf("%d", out) != 1) {
        while ((c = getchar()) != '\n' && c != EOF) {}
        return 0;
    }
    while ((c = getchar()) != '\n' && c != EOF) {}
    return 1;
}
