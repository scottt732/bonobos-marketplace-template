// The smallest useful app: it shows a number, changes it with the dial, and remembers it.
#include <cstdio>
#include "ui.hpp"

namespace {

int s_count;
lv_obj_t *s_number;

void refresh()
{
    char text[16];
    snprintf(text, sizeof(text), "%d", s_count);
    ui::set_text(s_number, text);
}

// Called once, when the app was loaded
void start()
{
    s_count = bos_get_int(bos_self, "count", 0);
}

// Called when the app comes to the front. What you put on the screen is deleted after it closes.
void open(lv_obj_t *screen)
{
    ui::black(screen);
    s_number = bos_ui_label(screen, bos_font(44), BOS_COLOR_TEXT);
    lv_obj_center(s_number);
    lv_obj_t *hint = bos_ui_label(screen, bos_font_text(), BOS_COLOR_HINT);
    lv_label_set_text(hint, "Turn the dial");
    lv_obj_align(hint, LV_ALIGN_CENTER, 0, 60);
    refresh();
}

void turn(int steps)
{
    s_count += steps;
    bos_set_int(bos_self, "count", s_count);
    refresh();
}

} // namespace

extern "C" const bos_app_t bos_app = {
    .start = start,
    .open = open,
    .turn = turn,
};
