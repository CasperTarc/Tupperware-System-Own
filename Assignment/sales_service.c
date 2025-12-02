#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sales.h"
#include <stdio.h>
#include <string.h>

/* Business-level helpers. These use the repo functions (sales_repo.c) and the boundary printer. */

/* Display all sales (UI-level helper) */
void sales_display_all(void) {
    Sales arr[NUM_OF_SALES];
    int n = sales_load_all(arr, NUM_OF_SALES);
    boundary_print_sales(arr, n);
}

/* Compute total payments across an array (pure calculation) */
double sales_total_payment(const Sales* arr, int n) {
    double total = 0.0;
    if (!arr || n <= 0) return total;
    for (int i = 0; i < n; ++i) total += arr[i].salesPayment;
    return total;
}

/* Delete by id (returns 0 on success, -1 on error) */
int sales_delete_by_id(int id) {
    Sales arr[NUM_OF_SALES];
    int n = sales_load_all(arr, NUM_OF_SALES);
    if (n <= 0) return -1;
    int idx = -1;
    for (int i = 0; i < n; ++i) {
        if (arr[i].salesId == id) { idx = i; break; }
    }
    if (idx == -1) return -1;
    /* remove item */
    for (int i = idx; i < n - 1; ++i) arr[i] = arr[i + 1];
    return sales_save_all(arr, n - 1);
}

/* Update order by index (0-based). Returns 0 on success. */
int sales_update_order_by_index(int idx, const Sales* newVal) {
    if (!newVal) return -1;
    Sales arr[NUM_OF_SALES];
    int n = sales_load_all(arr, NUM_OF_SALES);
    if (n <= 0) return -1;
    if (idx < 0 || idx >= n) return -1;
    arr[idx] = *newVal;
    return sales_save_all(arr, n);
}

/* Thin wrapper to add a sale using repo. Returns 0 on success. */
int sales_add_order_and_report(const Sales* s) {
    if (!s) return -1;
    return sales_add_order(s);
}