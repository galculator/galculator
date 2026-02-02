#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <glib.h>
#include <gtk/gtk.h> // Needed because galculator.h includes it

#include "../src/galculator.h"
#include "../src/flex_parser.h"
#include "../src/general_functions.h"

// Mock globals
s_array		memory = {NULL, 0};
s_preferences	prefs;
s_constant 	*constant = NULL;
s_user_function	*user_function = NULL;
s_current_status	current_status;
ALG_OBJECT	*main_alg = NULL;

// Stubs for functions that might be called but we don't link
// If we link minimal objects, we might miss some symbols.

// ui_formula_entry_insert is not called by parser, but by callbacks.
// callbacks calls ui_... functions.
// parser calls alg_add_token (calc_basic), math functions, etc.

// We need to initialize constant and user_function to NULL-terminated arrays if they are iterated.
// In the code: while (constant[counter].name != NULL)
// So we should allocate at least one element with name=NULL.

void setup_globals() {
    constant = (s_constant *) malloc(sizeof(s_constant));
    constant[0].name = NULL;

    user_function = (s_user_function *) malloc(sizeof(s_user_function));
    user_function[0].name = NULL;
    
    // Default current_status if needed
    current_status.number = CS_DEC;
    current_status.angle = CS_DEG; // or whatever
}

// Stubs for linker errors
GtkBuilder *main_window_xml = NULL;
char dec_point[2] = ".";

void display_result_set(char *s, int b, double d) {}
void display_stack_remove() {}
void display_stack_create() {}
void ui_formula_entry_set(const char *text) {}
double display_result_get_double(int n) { return 0.0; }
void display_result_set_double(double d, int n) {}
void display_stack_set_yzt_double(double *stack, int n) {}
void display_stack_set_yzt(char **stack) {}
char *display_result_get() { return "0"; }
char **display_stack_get_yzt() { return NULL; }
void display_change_option(int opt, int val) {}
void display_result_backspace(int n) {}
void ui_formula_entry_backspace() {}
int display_module_bracket_label_update(int mode) { return 0; }
void on_operation_button_clicked(GtkToggleButton *button, gpointer user_data) {}

// Structure to define a test case
typedef struct {
    const char *expression;
    double expected_result;
    double tolerance; // Use a small epsilon for float comparison
    const char *description;
} TestCase;

int run_test_case(TestCase test) {
    printf("Running test: %s [%s]\n", test.description, test.expression);
    
    s_flex_parser_result result = flex_parser(test.expression);

    if (result.error) {
        printf("  [FAILED] Parser error for expression: '%s'\n", test.expression);
        return 0; // Fail
    }

    double diff = (double)result.value - test.expected_result;
    if (diff < 0) diff = -diff;

    if (diff <= test.tolerance) {
        printf("  [PASSED] Result: %f (Expected: %f)\n", (double)result.value, test.expected_result);
        return 1; // Pass
    } else {
        printf("  [FAILED] Result: %f (Expected: %f)\n", (double)result.value, test.expected_result);
        return 0; // Fail
    }
}

int main(int argc, char **argv) {
    setup_globals();
    
    TestCase tests[] = {
        {"10 mod 3", 1.0, 0.0001, "Simple Modulo"},
        {"17 mod 5", 2.0, 0.0001, "Another Modulo"},
        {"2 + 2", 4.0, 0.0001, "Basic Addition"},
        {"3 * 4 + 2", 14.0, 0.0001, "Precedence"},
        {NULL, 0, 0, NULL} // Sentinel
    };

    int passed = 0;
    int total = 0;
    int i = 0;

    printf("Starting Parser Test Suite...\n");
    printf("=============================\n");

    while (tests[i].expression != NULL) {
        total++;
        if (run_test_case(tests[i])) {
            passed++;
        }
        i++;
    }

    printf("=============================\n");
    printf("Summary: %d/%d tests passed.\n", passed, total);

    if (passed == total) {
        return 0; // Success
    } else {
        return 1; // Failure
    }
}
