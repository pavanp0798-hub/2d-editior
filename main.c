#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 50
#define HEIGHT 20
#define MAX_SHAPES 100

// Background and drawing characters as per requirements
#define BG_CHAR '_'
#define FG_CHAR '*'

// Shape types
typedef enum {
    SHAPE_LINE,
    SHAPE_RECTANGLE,
    SHAPE_CIRCLE,
    SHAPE_TRIANGLE
} ShapeType;

// Shape-specific parameters
typedef struct {
    int x1, y1;
    int x2, y2;
} LineParams;

typedef struct {
    int x, y;
    int width, height;
} RectParams;

typedef struct {
    int xc, yc;
    int radius;
} CircleParams;

typedef struct {
    int x1, y1;
    int x2, y2;
    int x3, y3;
} TriangleParams;

// Shape wrapper structure
typedef struct {
    int id;
    ShapeType type;
    union {
        LineParams line;
        RectParams rect;
        CircleParams circle;
        TriangleParams triangle;
    } data;
} Shape;

// Global state
Shape shapes[MAX_SHAPES];
int shape_count = 0;
int next_shape_id = 1;
char canvas[HEIGHT][WIDTH];

// Helper to check coordinates bounds
int is_valid_x(int x) {
    return x >= 0 && x < WIDTH;
}

int is_valid_y(int y) {
    return y >= 0 && y < HEIGHT;
}

// Robust input function to read an integer with bounds checking
int read_int(const char *prompt, int min_val, int max_val) {
    int val;
    char term;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d%c", &val, &term) == 2 && (term == '\n' || term == ' ' || term == '\t')) {
            if (val >= min_val && val <= max_val) {
                // Consume any extra chars on this line if they were whitespaces
                if (term != '\n') {
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
                return val;
            } else {
                printf("  [Error]: Value must be between %d and %d. Please try again.\n", min_val, max_val);
            }
        } else {
            printf("  [Error]: Invalid integer input. Please try again.\n");
            // Clear standard input buffer
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
    }
}

// Function to clear canvas
void clear_canvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = BG_CHAR;
        }
    }
}

// Function to display the canvas with axis rulers
void display_canvas() {
    printf("\n");
    // Print column header tens
    printf("     ");
    for (int x = 0; x < WIDTH; x++) {
        if (x % 10 == 0) {
            printf("%d ", x / 10);
        } else {
            printf("  ");
        }
    }
    printf("\n");

    // Print column header units
    printf("     ");
    for (int x = 0; x < WIDTH; x++) {
        printf("%d ", x % 10);
    }
    printf("\n");

    // Top border
    printf("   +");
    for (int x = 0; x < WIDTH; x++) {
        printf("--");
    }
    printf("-+\n");

    // Canvas rows
    for (int y = 0; y < HEIGHT; y++) {
        printf("%02d | ", y);
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", canvas[y][x]);
        }
        printf("|\n");
    }

    // Bottom border
    printf("   +");
    for (int x = 0; x < WIDTH; x++) {
        printf("--");
    }
    printf("-+\n\n");
}

// Bresenham's Line Algorithm
void draw_line(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int err = dx - dy;

    while (1) {
        if (is_valid_x(x1) && is_valid_y(y1)) {
            canvas[y1][x1] = FG_CHAR;
        }
        if (x1 == x2 && y1 == y2) {
            break;
        }
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

// Rectangle Drawing Function (Outline)
void draw_rectangle(int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;
    
    // Draw top and bottom horizontal borders
    for (int i = 0; i < w; i++) {
        int cur_x = x + i;
        if (is_valid_x(cur_x)) {
            if (is_valid_y(y)) canvas[y][cur_x] = FG_CHAR;
            if (is_valid_y(y + h - 1)) canvas[y + h - 1][cur_x] = FG_CHAR;
        }
    }
    // Draw left and right vertical borders
    for (int i = 0; i < h; i++) {
        int cur_y = y + i;
        if (is_valid_y(cur_y)) {
            if (is_valid_x(x)) canvas[cur_y][x] = FG_CHAR;
            if (is_valid_x(x + w - 1)) canvas[cur_y][x + w - 1] = FG_CHAR;
        }
    }
}

// Midpoint Circle Drawing Algorithm
void draw_circle(int xc, int yc, int r) {
    if (r < 0) return;
    if (r == 0) {
        if (is_valid_x(xc) && is_valid_y(yc)) {
            canvas[yc][xc] = FG_CHAR;
        }
        return;
    }

    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    // Helper macro to plot symmetric octant points safely
    #define PLOT(px, py) do { \
        if (is_valid_x(px) && is_valid_y(py)) { \
            canvas[py][px] = FG_CHAR; \
        } \
    } while(0)

    PLOT(xc + x, yc + y);
    PLOT(xc - x, yc + y);
    PLOT(xc + x, yc - y);
    PLOT(xc - x, yc - y);
    PLOT(xc + y, yc + x);
    PLOT(xc - y, yc + x);
    PLOT(xc + y, yc - x);
    PLOT(xc - y, yc - x);

    while (y >= x) {
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        PLOT(xc + x, yc + y);
        PLOT(xc - x, yc + y);
        PLOT(xc + x, yc - y);
        PLOT(xc - x, yc - y);
        PLOT(xc + y, yc + x);
        PLOT(xc - y, yc + x);
        PLOT(xc + y, yc - x);
        PLOT(xc - y, yc - x);
    }
    #undef PLOT
}

// Triangle Drawing Function (Outline)
void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(x1, y1, x2, y2);
    draw_line(x2, y2, x3, y3);
    draw_line(x3, y3, x1, y1);
}

// Render all active shapes onto the canvas
void render_all() {
    clear_canvas();
    for (int i = 0; i < shape_count; i++) {
        Shape s = shapes[i];
        switch (s.type) {
            case SHAPE_LINE:
                draw_line(s.data.line.x1, s.data.line.y1, s.data.line.x2, s.data.line.y2);
                break;
            case SHAPE_RECTANGLE:
                draw_rectangle(s.data.rect.x, s.data.rect.y, s.data.rect.width, s.data.rect.height);
                break;
            case SHAPE_CIRCLE:
                draw_circle(s.data.circle.xc, s.data.circle.yc, s.data.circle.radius);
                break;
            case SHAPE_TRIANGLE:
                draw_triangle(s.data.triangle.x1, s.data.triangle.y1, 
                              s.data.triangle.x2, s.data.triangle.y2, 
                              s.data.triangle.x3, s.data.triangle.y3);
                break;
        }
    }
}

// Display shape list details
void list_shapes() {
    if (shape_count == 0) {
        printf("No shapes currently in the editor.\n");
        return;
    }
    printf("\n=== Active Shapes List ===\n");
    printf("%-5s %-12s %-40s\n", "ID", "Type", "Details");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < shape_count; i++) {
        Shape s = shapes[i];
        switch (s.type) {
            case SHAPE_LINE:
                printf("%-5d %-12s Line from (%d, %d) to (%d, %d)\n", 
                       s.id, "Line", s.data.line.x1, s.data.line.y1, s.data.line.x2, s.data.line.y2);
                break;
            case SHAPE_RECTANGLE:
                printf("%-5d %-12s Rect at (%d, %d), W=%d, H=%d\n", 
                       s.id, "Rectangle", s.data.rect.x, s.data.rect.y, s.data.rect.width, s.data.rect.height);
                break;
            case SHAPE_CIRCLE:
                printf("%-5d %-12s Circle at (%d, %d), R=%d\n", 
                       s.id, "Circle", s.data.circle.xc, s.data.circle.yc, s.data.circle.radius);
                break;
            case SHAPE_TRIANGLE:
                printf("%-5d %-12s Triangle (%d, %d), (%d, %d), (%d, %d)\n", 
                       s.id, "Triangle", 
                       s.data.triangle.x1, s.data.triangle.y1, 
                       s.data.triangle.x2, s.data.triangle.y2, 
                       s.data.triangle.x3, s.data.triangle.y3);
                break;
        }
    }
    printf("==========================\n");
}

// Prompt and populate parameters for a shape type
void input_shape_params(ShapeType type, Shape *s) {
    s->type = type;
    switch (type) {
        case SHAPE_LINE:
            printf("\nEnter Line coordinates:\n");
            s->data.line.x1 = read_int("  Start X (0-49): ", 0, WIDTH - 1);
            s->data.line.y1 = read_int("  Start Y (0-19): ", 0, HEIGHT - 1);
            s->data.line.x2 = read_int("  End X (0-49):   ", 0, WIDTH - 1);
            s->data.line.y2 = read_int("  End Y (0-19):   ", 0, HEIGHT - 1);
            break;
        case SHAPE_RECTANGLE:
            printf("\nEnter Rectangle parameters:\n");
            s->data.rect.x = read_int("  Top-Left X (0-49): ", 0, WIDTH - 1);
            s->data.rect.y = read_int("  Top-Left Y (0-19): ", 0, HEIGHT - 1);
            s->data.rect.width = read_int("  Width (1-50):      ", 1, WIDTH);
            s->data.rect.height = read_int("  Height (1-20):     ", 1, HEIGHT);
            break;
        case SHAPE_CIRCLE:
            printf("\nEnter Circle parameters:\n");
            s->data.circle.xc = read_int("  Center X (0-49): ", 0, WIDTH - 1);
            s->data.circle.yc = read_int("  Center Y (0-19): ", 0, HEIGHT - 1);
            s->data.circle.radius = read_int("  Radius (0-25):   ", 0, 25);
            break;
        case SHAPE_TRIANGLE:
            printf("\nEnter Triangle vertices:\n");
            s->data.triangle.x1 = read_int("  Vertex 1 X (0-49): ", 0, WIDTH - 1);
            s->data.triangle.y1 = read_int("  Vertex 1 Y (0-19): ", 0, HEIGHT - 1);
            s->data.triangle.x2 = read_int("  Vertex 2 X (0-49): ", 0, WIDTH - 1);
            s->data.triangle.y2 = read_int("  Vertex 2 Y (0-19): ", 0, HEIGHT - 1);
            s->data.triangle.x3 = read_int("  Vertex 3 X (0-49): ", 0, WIDTH - 1);
            s->data.triangle.y3 = read_int("  Vertex 3 Y (0-19): ", 0, HEIGHT - 1);
            break;
    }
}

// Add an object
void menu_add_object() {
    if (shape_count >= MAX_SHAPES) {
        printf("Error: Canvas contains the maximum allowed number of shapes (%d).\n", MAX_SHAPES);
        return;
    }

    printf("\n--- Add New Object ---\n");
    printf("  1. Line\n");
    printf("  2. Rectangle\n");
    printf("  3. Circle\n");
    printf("  4. Triangle\n");
    printf("  5. Back to Main Menu\n");
    
    int choice = read_int("Select shape type (1-5): ", 1, 5);
    if (choice == 5) return;

    ShapeType type;
    if (choice == 1) type = SHAPE_LINE;
    else if (choice == 2) type = SHAPE_RECTANGLE;
    else if (choice == 3) type = SHAPE_CIRCLE;
    else type = SHAPE_TRIANGLE;

    Shape s;
    s.id = next_shape_id++;
    input_shape_params(type, &s);
    
    shapes[shape_count++] = s;
    render_all();
    printf("Shape added successfully (ID: %d).\n", s.id);
    display_canvas();
}

// Delete an object
void menu_delete_object() {
    if (shape_count == 0) {
        printf("No shapes available to delete.\n");
        return;
    }

    list_shapes();
    int target_id = read_int("Enter the ID of the shape to delete: ", 1, next_shape_id - 1);

    int target_index = -1;
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].id == target_id) {
            target_index = i;
            break;
        }
    }

    if (target_index == -1) {
        printf("Error: Shape ID %d not found.\n", target_id);
        return;
    }

    // Shift shapes to remove the target
    for (int i = target_index; i < shape_count - 1; i++) {
        shapes[i] = shapes[i + 1];
    }
    shape_count--;
    
    render_all();
    printf("Shape ID %d deleted successfully.\n", target_id);
    display_canvas();
}

// Modify an object
void menu_modify_object() {
    if (shape_count == 0) {
        printf("No shapes available to modify.\n");
        return;
    }

    list_shapes();
    int target_id = read_int("Enter the ID of the shape to modify: ", 1, next_shape_id - 1);

    int target_index = -1;
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].id == target_id) {
            target_index = i;
            break;
        }
    }

    if (target_index == -1) {
        printf("Error: Shape ID %d not found.\n", target_id);
        return;
    }

    printf("\nModifying shape ID %d:\n", target_id);
    
    // We modify parameters in-place but keep the ID
    ShapeType type = shapes[target_index].type;
    Shape s;
    s.id = target_id;
    input_shape_params(type, &s);

    shapes[target_index] = s;
    render_all();
    printf("Shape ID %d modified successfully.\n", target_id);
    display_canvas();
}

// Clear all shapes
void menu_clear_canvas() {
    if (shape_count == 0) {
        printf("Canvas is already clear.\n");
        return;
    }
    
    printf("\nAre you sure you want to delete ALL shapes? This action cannot be undone.\n");
    printf("  1. Yes, clear all shapes\n");
    printf("  2. No, cancel\n");
    int choice = read_int("Choice (1-2): ", 1, 2);
    if (choice == 1) {
        shape_count = 0;
        render_all();
        printf("Canvas cleared successfully.\n");
        display_canvas();
    } else {
        printf("Clear canvas cancelled.\n");
    }
}

// Main Driver Loop
int main(int argc, char *argv[]) {
    // Set standard canvas buffer to initial state
    clear_canvas();
    
    // Check for automated test mode
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        printf("Running in automated test mode...\n");
        
        // Shape 1: Line
        Shape s1;
        s1.id = next_shape_id++;
        s1.type = SHAPE_LINE;
        s1.data.line.x1 = 0;
        s1.data.line.y1 = 0;
        s1.data.line.x2 = 49;
        s1.data.line.y2 = 19;
        shapes[shape_count++] = s1;

        // Shape 2: Rectangle
        Shape s2;
        s2.id = next_shape_id++;
        s2.type = SHAPE_RECTANGLE;
        s2.data.rect.x = 4;
        s2.data.rect.y = 2;
        s2.data.rect.width = 12;
        s2.data.rect.height = 6;
        shapes[shape_count++] = s2;

        // Shape 3: Circle
        Shape s3;
        s3.id = next_shape_id++;
        s3.type = SHAPE_CIRCLE;
        s3.data.circle.xc = 35;
        s3.data.circle.yc = 9;
        s3.data.circle.radius = 6;
        shapes[shape_count++] = s3;

        // Shape 4: Triangle
        Shape s4;
        s4.id = next_shape_id++;
        s4.type = SHAPE_TRIANGLE;
        s4.data.triangle.x1 = 15;
        s4.data.triangle.y1 = 12;
        s4.data.triangle.x2 = 25;
        s4.data.triangle.y2 = 12;
        s4.data.triangle.x3 = 20;
        s4.data.triangle.y3 = 18;
        shapes[shape_count++] = s4;

        render_all();
        printf("\n================ AUTOMATED TEST CANVAS ================\n");
        display_canvas();
        list_shapes();
        return 0;
    }
    
    printf("===========================================\n");
    printf("     Welcome to the C 2D Graphics Editor    \n");
    printf("===========================================\n");
    printf(" Canvas size: %d columns (X) x %d rows (Y)\n", WIDTH, HEIGHT);
    printf(" Origin (0,0) is at the top-left corner.\n");
    printf(" Horizontal axes are 0-49, vertical axes 0-19.\n");
    
    display_canvas();

    while (1) {
        printf("=== MAIN MENU ===\n");
        printf("  1. Draw / Add Object\n");
        printf("  2. Delete Object\n");
        printf("  3. Modify Object\n");
        printf("  4. Display Canvas\n");
        printf("  5. List Active Shapes\n");
        printf("  6. Clear All Shapes\n");
        printf("  7. Exit Editor\n");
        printf("-----------------\n");
        
        int choice = read_int("Enter choice (1-7): ", 1, 7);
        switch (choice) {
            case 1:
                menu_add_object();
                break;
            case 2:
                menu_delete_object();
                break;
            case 3:
                menu_modify_object();
                break;
            case 4:
                display_canvas();
                break;
            case 5:
                list_shapes();
                break;
            case 6:
                menu_clear_canvas();
                break;
            case 7:
                printf("\nExiting editor. Goodbye!\n");
                return 0;
        }
    }
    return 0;
}
