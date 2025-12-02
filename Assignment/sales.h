#ifndef SALES_H
#define SALES_H

#include <stdio.h>

#define NUM_OF_SALES 1000
#define MAX_NAME_LENGTH 100
#define MAX_DESC_LENGTH 200

typedef struct {
    int itemId;
    char itemName[MAX_NAME_LENGTH];
    double itemPrice;
    int itemQuantity;
    int numItems;
} Item;

typedef struct {
    int salesId;
    char salesName[MAX_NAME_LENGTH];
    char salesDescription[MAX_DESC_LENGTH];
    int salesAmount;
    char paymentMethod[20];
    char shippingInfo[20];
    double salesPayment;
    Item item;
} Sales;

/* Repository API */
int  sales_load_all(Sales* outArray, int max);   /* returns count loaded (0 if none or error) */
int  sales_save_all(const Sales* arr, int n);    /* overwrite sales file, 0 == success */
int  sales_add_order(const Sales* s);            /* append single record, 0 == success */

/* Service-level API (sales_service.c) */
void sales_display_all(void);
double sales_total_payment(const Sales* arr, int n);
int  sales_delete_by_id(int id);                 /* 0 == success, -1 == error */
int  sales_update_order_by_index(int idx, const Sales* newVal);
int  sales_add_order_and_report(const Sales* s);

/* Boundary / UI helpers (sales_boundary.c) */
void boundary_collect_sale(Sales* s);            /* collect input from console into Sales */
void boundary_print_sales(const Sales* arr, int n);

#endif
