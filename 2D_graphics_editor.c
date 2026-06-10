/* 2D ASCII Graphics Editor
   Background: '_'  |  Shape outlines: '*'  |  Canvas: 80x30 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS        30
#define COLS        80
#define BG          '_'
#define FG          '*'
#define MAX_OBJECTS 50

#define OBJ_CIRCLE    1
#define OBJ_RECTANGLE 2
#define OBJ_LINE      3
#define OBJ_TRIANGLE  4

typedef struct {
    int type;
    int x1, y1, x2, y2, x3, y3;
    int radius;
} Object;

char   canvas[ROWS][COLS];
Object objects[MAX_OBJECTS];
int    obj_count = 0;

/* fill every cell with background character */
void init_canvas(void) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            canvas[r][c] = BG;
}

/* write one pixel, ignore out-of-bounds */
void set_pixel(int r, int c, char ch) {
    if (r >= 0 && r < ROWS && c >= 0 && c < COLS)
        canvas[r][c] = ch;
}

/* Bresenham line: steps row-by-row on steep, col-by-col on shallow */
void draw_line_pixels(int r1, int c1, int r2, int c2, char ch) {
    int dr = abs(r2-r1), dc = abs(c2-c1);
    int sr = (r1 < r2) ? 1 : -1;
    int sc = (c1 < c2) ? 1 : -1;

    if (dc == 0) { for (int r=r1; r!=r2+sr; r+=sr) set_pixel(r,c1,ch); return; }
    if (dr == 0) { for (int c=c1; c!=c2+sc; c+=sc) set_pixel(r1,c,ch); return; }

    if (dr >= dc) {
        int err = dr/2, c = c1;
        for (int r=r1; r!=r2+sr; r+=sr) {
            set_pixel(r, c, ch);
            err -= dc;
            if (err < 0) { c += sc; err += dr; }
        }
    } else {
        int err = dc/2, r = r1;
        for (int c=c1; c!=c2+sc; c+=sc) {
            set_pixel(r, c, ch);
            err -= dr;
            if (err < 0) { r += sr; err += dc; }
        }
    }
}

/* Bresenham circle: plots 8 symmetric points per step */
void draw_circle_pixels(int cr, int cc, int radius, char ch) {
    int x = radius, y = 0, err = 1 - radius;
    while (x >= y) {
        set_pixel(cr+y, cc+x, ch); set_pixel(cr+y, cc-x, ch);
        set_pixel(cr-y, cc+x, ch); set_pixel(cr-y, cc-x, ch);
        set_pixel(cr+x, cc+y, ch); set_pixel(cr+x, cc-y, ch);
        set_pixel(cr-x, cc+y, ch); set_pixel(cr-x, cc-y, ch);
        y++;
        if (err < 0) err += 2*y + 1;
        else         { x--; err += 2*(y-x) + 1; }
    }
}

/* draw four sides using the line function */
void draw_rectangle_pixels(int r1, int c1, int r2, int c2, char ch) {
    if (r1 > r2) { int t=r1; r1=r2; r2=t; }
    if (c1 > c2) { int t=c1; c1=c2; c2=t; }
    draw_line_pixels(r1, c1, r1, c2, ch);
    draw_line_pixels(r2, c1, r2, c2, ch);
    draw_line_pixels(r1, c1, r2, c1, ch);
    draw_line_pixels(r1, c2, r2, c2, ch);
}

/* draw three sides using the line function */
void draw_triangle_pixels(int r1,int c1,int r2,int c2,int r3,int c3,char ch) {
    draw_line_pixels(r1,c1, r2,c2, ch);
    draw_line_pixels(r2,c2, r3,c3, ch);
    draw_line_pixels(r3,c3, r1,c1, ch);
}

/* paint one object onto the canvas with the given character */
void paint_object(Object *o, char ch) {
    switch (o->type) {
        case OBJ_CIRCLE:
            draw_circle_pixels(o->y1, o->x1, o->radius, ch); break;
        case OBJ_RECTANGLE:
            draw_rectangle_pixels(o->y1, o->x1, o->y2, o->x2, ch); break;
        case OBJ_LINE:
            draw_line_pixels(o->y1, o->x1, o->y2, o->x2, ch); break;
        case OBJ_TRIANGLE:
            draw_triangle_pixels(o->y1,o->x1, o->y2,o->x2, o->y3,o->x3, ch); break;
    }
}

/* reset canvas and redraw all objects */
void render(void) {
    init_canvas();
    for (int i = 0; i < obj_count; i++)
        paint_object(&objects[i], FG);
}

void display_canvas(void) {
    render();
    printf("+");
    for (int c = 0; c < COLS; c++) printf("-");
    printf("+\n");
    for (int r = 0; r < ROWS; r++) {
        printf("|");
        for (int c = 0; c < COLS; c++) putchar(canvas[r][c]);
        printf("|\n");
    }
    printf("+");
    for (int c = 0; c < COLS; c++) printf("-");
    printf("+\n");
    printf("  Objects in picture: %d\n\n", obj_count);
}

/* read integer from user, retry on bad input */
int read_int(const char *prompt) {
    int v;
    printf("%s", prompt);
    while (scanf("%d", &v) != 1) {
        printf("  Invalid – enter an integer: ");
        while (getchar() != '\n');
    }
    return v;
}

/* read column (0 to COLS-1), reject out-of-range */
int read_col(const char *prompt) {
    int v;
    while (1) {
        v = read_int(prompt);
        if (v >= 0 && v < COLS) return v;
        printf("  Column must be 0-%d. Got %d – try again.\n", COLS-1, v);
    }
}

/* read row (0 to ROWS-1), reject out-of-range */
int read_row(const char *prompt) {
    int v;
    while (1) {
        v = read_int(prompt);
        if (v >= 0 && v < ROWS) return v;
        printf("  Row must be 0-%d. Got %d – try again.\n", ROWS-1, v);
    }
}

/* read positive radius */
int read_radius(const char *prompt) {
    int v;
    while (1) {
        v = read_int(prompt);
        if (v > 0) return v;
        printf("  Radius must be > 0. Try again.\n");
    }
}

void add_circle(void) {
    if (obj_count >= MAX_OBJECTS) { puts("  Object list full!"); return; }
    Object *o = &objects[obj_count];
    o->type   = OBJ_CIRCLE;
    printf("  Centre:\n");
    o->x1     = read_col("    Column (x, 0-79): ");
    o->y1     = read_row("    Row    (y, 0-29): ");
    o->radius = read_radius("  Radius: ");
    obj_count++;
    printf("  Circle #%d added.\n\n", obj_count);
    display_canvas();
}

void add_rectangle(void) {
    if (obj_count >= MAX_OBJECTS) { puts("  Object list full!"); return; }
    Object *o = &objects[obj_count];
    o->type = OBJ_RECTANGLE;
    printf("  Top-left corner:\n");
    o->x1 = read_col("    Column (x1, 0-79): ");
    o->y1 = read_row("    Row    (y1, 0-29): ");
    printf("  Bottom-right corner:\n");
    o->x2 = read_col("    Column (x2, 0-79): ");
    o->y2 = read_row("    Row    (y2, 0-29): ");
    if (o->x1 == o->x2 && o->y1 == o->y2) {
        puts("  Same point for both corners – cancelled.");
        return;
    }
    obj_count++;
    printf("  Rectangle #%d added.\n\n", obj_count);
    display_canvas();
}

void add_line(void) {
    if (obj_count >= MAX_OBJECTS) { puts("  Object list full!"); return; }
    Object *o = &objects[obj_count];
    o->type = OBJ_LINE;
    printf("  Start:\n");
    o->x1 = read_col("    Column (x1, 0-79): ");
    o->y1 = read_row("    Row    (y1, 0-29): ");
    printf("  End:\n");
    o->x2 = read_col("    Column (x2, 0-79): ");
    o->y2 = read_row("    Row    (y2, 0-29): ");
    obj_count++;
    printf("  Line #%d added.\n\n", obj_count);
    display_canvas();
}

void add_triangle(void) {
    if (obj_count >= MAX_OBJECTS) { puts("  Object list full!"); return; }
    Object *o = &objects[obj_count];
    o->type = OBJ_TRIANGLE;
    printf("  Vertex 1:\n");
    o->x1 = read_col("    Column (x1, 0-79): ");
    o->y1 = read_row("    Row    (y1, 0-29): ");
    printf("  Vertex 2:\n");
    o->x2 = read_col("    Column (x2, 0-79): ");
    o->y2 = read_row("    Row    (y2, 0-29): ");
    printf("  Vertex 3:\n");
    o->x3 = read_col("    Column (x3, 0-79): ");
    o->y3 = read_row("    Row    (y3, 0-29): ");
    obj_count++;
    printf("  Triangle #%d added.\n\n", obj_count);
    display_canvas();
}

static const char *type_name(int t) {
    switch (t) {
        case OBJ_CIRCLE:    return "Circle";
        case OBJ_RECTANGLE: return "Rectangle";
        case OBJ_LINE:      return "Line";
        case OBJ_TRIANGLE:  return "Triangle";
        default:            return "Unknown";
    }
}

void list_objects(void) {
    if (obj_count == 0) { puts("  No objects in picture."); return; }
    puts("\n  # | Type       | Parameters");
    puts("  --+------------+---------------------------------------");
    for (int i = 0; i < obj_count; i++) {
        Object *o = &objects[i];
        printf("  %2d| %-10s | ", i+1, type_name(o->type));
        switch (o->type) {
            case OBJ_CIRCLE:
                printf("centre(%d,%d) radius=%d", o->x1, o->y1, o->radius); break;
            case OBJ_RECTANGLE:
                printf("top-left(%d,%d) bottom-right(%d,%d)", o->x1,o->y1,o->x2,o->y2); break;
            case OBJ_LINE:
                printf("from(%d,%d) to(%d,%d)", o->x1,o->y1,o->x2,o->y2); break;
            case OBJ_TRIANGLE:
                printf("(%d,%d) (%d,%d) (%d,%d)",
                       o->x1,o->y1, o->x2,o->y2, o->x3,o->y3); break;
        }
        putchar('\n');
    }
    putchar('\n');
}

void delete_object(void) {
    list_objects();
    if (obj_count == 0) return;
    int idx = read_int("  Object number to delete (0 to cancel): ");
    if (idx == 0) { puts("  Cancelled."); return; }
    if (idx < 1 || idx > obj_count) { puts("  Invalid number."); return; }
    idx--;
    /* shift remaining objects down by one */
    for (int i = idx; i < obj_count - 1; i++)
        objects[i] = objects[i+1];
    obj_count--;
    printf("  Deleted. %d object(s) remain.\n\n", obj_count);
    display_canvas();
}

void print_menu(void) {
    puts("╔══════════════════════════════════╗");
    puts("║    2D ASCII Graphics Editor      ║");
    puts("╠══════════════════════════════════╣");
    puts("║  Canvas : 80 cols x 30 rows      ║");
    puts("║  BG='_'   Shapes='*'             ║");
    puts("║  x = column (0-79)               ║");
    puts("║  y = row    (0-29)               ║");
    puts("╠══════════════════════════════════╣");
    puts("║  1. Display picture              ║");
    puts("║  2. Add circle                   ║");
    puts("║  3. Add rectangle                ║");
    puts("║  4. Add line                     ║");
    puts("║  5. Add triangle                 ║");
    puts("║  6. List objects                 ║");
    puts("║  7. Delete object                ║");
    puts("║  8. Clear all                    ║");
    puts("║  0. Quit                         ║");
    puts("╚══════════════════════════════════╝");
    printf("Choice: ");
}

int main(void) {
    init_canvas();
    int choice;

    puts("\n  2D ASCII Graphics Editor");
    puts("  Canvas: 80 cols (x: 0-79)  x  30 rows (y: 0-29)");
    puts("  Background = '_'  |  All shapes drawn with '*'\n");

    do {
        print_menu();
        while (scanf("%d", &choice) != 1) {
            printf("  Enter a number: ");
            while (getchar() != '\n');
        }
        putchar('\n');

        switch (choice) {
            case 1: display_canvas(); break;
            case 2: add_circle();     break;
            case 3: add_rectangle();  break;
            case 4: add_line();       break;
            case 5: add_triangle();   break;
            case 6: list_objects();   break;
            case 7: delete_object();  break;
            case 8:
                obj_count = 0;
                init_canvas();
                puts("  Cleared.\n");
                display_canvas();
                break;
            case 0:
                puts("  Goodbye!");
                break;
            default:
                puts("  Unknown option – try again.");
        }
        putchar('\n');

    } while (choice != 0);

    return 0;
}
