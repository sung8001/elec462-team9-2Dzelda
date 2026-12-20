#include "../include/game.h"
#include "../include/ui.h"

extern void encounter_bokoblin(Player *p);
extern void encounter_guardian(Player *p);

static int prev_key = 0;
static struct timeval prev_time;

static int is_forest_path(int r, int c) {
    if (c == 7 && (r == 2 || r == 3)) return 1;
    if (c == 8 && (r >= 3 && r <= 7)) return 1;
    if (r == 7 && (c >= 2 && c <= 7)) return 1;
    if (c == 2 && (r >= 4 && r <= 6)) return 1;
    if ((r == 4 || r == 5) && (c == 1 || c == 3)) return 1;
    return 0;
}

static int can_walk(int r, int c) {
    if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE) return 0;
    if (r <= 2 && c <= 2) return 1;
    if (r <= 2 && c >= 4 && c <= 6) return 1;
    if (r <= 2 && c >= 8 && c <= 10) return 1;
    if (r >= 8 && r <= 10 && c <= 2) return 1;
    if (r >= 8 && r <= 10 && c >= 8 && c <= 10) return 1;
    if (r >= 4 && r <= 6 && c >= 4 && c <= 6) return 1;
    if (r == 3 && c == 5) return 1;
    if (r == 0 && c == 3) return 1;
    if (r == 0 && c == 7) return 1;
    if (c == 0 && r >= 3 && r <= 7) return 1;
    if (r == 10 && c >= 3 && c <= 7) return 1;
    if (c == 10 && r >= 3 && r <= 7) return 1;
    if (is_forest_path(r, c)) return 1;
    return 0;
}

static int is_castle(int r, int c) {
    return (r >= 4 && r <= 6 && c >= 4 && c <= 6);
}

static void check_field_event(Player *p) {
    int r = rand() % 100;
    if (r < 5) {
        p->potions++;
        print_dialog("보물상자", "포션 +1 획득.");
    } else if (is_castle(p->y, p->x)) {
        if (r < 25) encounter_guardian(p);
    } else if (r < 11) {
        encounter_bokoblin(p);
    }
}

static int visited_gerudo = 0;
static int visited_zora = 0;
static int visited_rito = 0;
static int visited_woods = 0;

void reset_visited_story(void) {
    visited_gerudo = 0;
    visited_zora = 0;
    visited_rito = 0;
    visited_woods = 0;
}

static void check_first_entry_story(int ny, int nx) {
    if (!visited_woods && is_forest_path(ny, nx)) {
        visited_woods = 1;
        print_dialog("???", "여긴");
        print_dialog("???", "미로의숲....");
        print_dialog("???", "안개");
        print_dialog("???", "가득");
        print_dialog("???", "찾아라");
        print_dialog("???", "올바른 길");
        return;
    }
    if (!visited_gerudo && ny <= 2 && nx <= 2) {
        visited_gerudo = 1;
        print_dialog("겔드 여왕", "며칠째");
        print_dialog("겔드 여왕", "천둥이 쳐");
        print_dialog("겔드 여왕", "해결");
        print_dialog("겔드 여왕", "부탁");
        return;
    }
    if (!visited_zora && ny >= 8 && ny <= 10 && nx <= 2) {
        visited_zora = 1;
        print_dialog("조라 왕자", "용사!");
        print_dialog("조라 왕자", "코끼리 때문에");
        print_dialog("조라 왕자", "홍수가....");
        print_dialog("조라 왕자", "부탁해!!");
        return;
    }
    if (!visited_rito && ny <= 2 && nx >= 8 && nx <= 10) {
        visited_rito = 1;
        print_dialog("리토주민 1", "말썽이야...");
        print_dialog("리토주민 2", "하늘에...");
        print_dialog("리토주민 2", "괴물...");
        print_dialog("리토주민 1", "누가");
        print_dialog("리토주민 1", "해결좀....");
        return;
    }
}

int move_player(Player *p, int key) {
    struct timeval now;
    gettimeofday(&now, NULL);

    long dt = (now.tv_sec - prev_time.tv_sec) * 1000 + (now.tv_usec - prev_time.tv_usec) / 1000;
    int step = 1;

    if (p->token_revali && !is_forest_path(p->y, p->x) && (key == prev_key) && (dt < 350)) {
        step = 2;
    }

    prev_key = key;
    prev_time = now;

    int nx = p->x;
    int ny = p->y;
    int moved = 0;

    if (key == 'w' || key == 'W' || key == KEY_UP) ny -= step;
    else if (key == 's' || key == 'S' || key == KEY_DOWN) ny += step;
    else if (key == 'a' || key == 'A' || key == KEY_LEFT) nx -= step;
    else if (key == 'd' || key == 'D' || key == KEY_RIGHT) nx += step;
    else return 0;

    int mid_ok = 1;
    if (step == 2) {
        int my = (p->y + ny) / 2;
        int mx = (p->x + nx) / 2;
        if (!can_walk(my, mx) || is_forest_path(my, mx)) mid_ok = 0;
    }

    int cur_f = is_forest_path(p->y, p->x);
    int nxt_f = is_forest_path(ny, nx);
    int gate_ok = 1;
    if (!cur_f && nxt_f) {
        if (!(p->y == 2 && p->x == 6 && ny == 2 && nx == 7)) gate_ok = 0;
    } else if (cur_f && !nxt_f) {
        if (!(p->y == 2 && p->x == 7 && ny == 2 && nx == 6)) gate_ok = 0;
    }

    if (cur_f && !nxt_f) {
        if (!(p->y == 2 && p->x == 7 && ny == 2 && nx == 6)) {
            p->y = 2;
            p->x = 7;
            print_dialog("???", "안개 속에서 길을 잃어 입구로 돌아갑니다...");
            return 1;
        }
    }

    if (mid_ok && gate_ok && can_walk(ny, nx)) {
        if (nx != p->x || ny != p->y) {
            p->x = nx;
            p->y = ny;
            moved = 1;

            int event_tile =
                (ny == 4 && nx == 2) ||
                (ny == 5 && nx == 5) ||
                (ny == 0 && nx == 0) ||
                (ny == 10 && nx == 0) ||
                (ny == 10 && nx == 10) ||
                (ny == 0 && nx == 10);

            check_first_entry_story(ny, nx);

            if (!event_tile && !is_forest_path(ny, nx)) {
                check_field_event(p);
            }
        }
    }

    return moved;
}