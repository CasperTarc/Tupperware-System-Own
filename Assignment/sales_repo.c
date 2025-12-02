#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sales.h"
#include <stdio.h>
#include <string.h>

static const char* SALES_FILE = "sales.txt";

/* Parse one line into Sales structure.
   Format expected (matches original code):
   %d|%[^|]|%[^|]|%d|%[^|]|%[^|]|%lf|%d|%[^|]|%lf|%d|%d
   Fields: salesId, salesName, salesDescription, salesAmount, paymentMethod, shippingInfo,
           salesPayment, itemId, itemName, itemPrice, itemQuantity, numItems
*/
static int parse_sale_line(const char* line, Sales* out) {
    if (!line || !out) return 0;
    /* clear out to avoid leftover data */
    memset(out, 0, sizeof(*out));
    int scanned = sscanf(line,
        "%d|%99[^|]|%199[^|]|%d|%19[^|]|%19[^|]|%lf|%d|%99[^|]|%lf|%d|%d",
        &out->salesId,
        out->salesName,
        out->salesDescription,
        &out->salesAmount,
        out->paymentMethod,
        out->shippingInfo,
        &out->salesPayment,
        &out->item.itemId,
        out->item.itemName,
        &out->item.itemPrice,
        &out->item.itemQuantity,
        &out->item.numItems
    );

    /* require at least one core fields (salesId ........ salesPayment) */
    return (scanned >= 7) ? 1 : 0;
}

/* Matching original file format */
static void format_sale_line(const Sales* s, char* buf, size_t bufsize) {
    if (!s || !buf) return;
    snprintf(buf, bufsize, "%d|%s|%s|%d|%s|%s|%.2f|%d|%s|%.2f|%d|%d\n",
        s->salesId,
        s->salesName,
        s->salesDescription,
        s->salesAmount,
        s->paymentMethod,
        s->shippingInfo,
        s->salesPayment,
        s->item.itemId,
        s->item.itemName,
        s->item.itemPrice,
        s->item.itemQuantity,
        s->item.numItems
    );
}

/* Load all sales into outArray (caller supplies space). Returns number loaded. */
int sales_load_all(Sales* outArray, int max) {
    if (!outArray || max <= 0) return 0;
    FILE* fp = fopen(SALES_FILE, "r");
    if (!fp) return 0;

    char line[1024];
    int count = 0;
    while (fgets(line, sizeof(line), fp)) {
        Sales s;
        if (parse_sale_line(line, &s)) {
            if (count < max) outArray[count++] = s;
            else break;
        }
    }
    fclose(fp);
    return count;
}

/* Save all sales (overwrite file). Returns 0 on success, -1 on error. */
int sales_save_all(const Sales* arr, int n) {
    if (!arr) return -1;
    FILE* fp = fopen(SALES_FILE, "w");
    if (!fp) return -1;
    char buf[1024];
    for (int i = 0; i < n; ++i) {
        format_sale_line(&arr[i], buf, sizeof(buf));
        fputs(buf, fp);
    }
    fclose(fp);
    return 0;
}

/* Append a single sale record to the sales file. Returns 0 on success. */
int sales_add_order(const Sales* s) {
    if (!s) return -1;
    FILE* fp = fopen(SALES_FILE, "a");
    if (!fp) return -1;
    char buf[1024];
    format_sale_line(s, buf, sizeof(buf));
    fputs(buf, fp);
    fclose(fp);
    return 0;
}