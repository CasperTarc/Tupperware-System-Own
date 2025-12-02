#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sales.h"
#include <stdio.h>
#include <string.h>

/* Console boundary helpers. LATRT REPLACE WITH GUI IMPLEMENTATION */

void boundary_collect_sale(Sales * s) {
    if (!s) return;
    /* zero structure to avoid garbage */
    memset(s, 0, sizeof(*s));

    printf("Sales ID (1-1000): ");
    if (scanf("%d", &s->salesId) != 1) { rewind(stdin); return; }
    rewind(stdin);

    printf("Sales Name: ");
    if (fgets(s->salesName, MAX_NAME_LENGTH, stdin) == NULL) s->salesName[0] = '\0';
    size_t L = strlen(s->salesName); if (L && s->salesName[L - 1] == '\n') s->salesName[L - 1] = '\0';

    printf("Sales Description: ");
    if (fgets(s->salesDescription, MAX_DESC_LENGTH, stdin) == NULL) s->salesDescription[0] = '\0';
    L = strlen(s->salesDescription); if (L && s->salesDescription[L - 1] == '\n') s->salesDescription[L - 1] = '\0';

    printf("Sales Amount (integer): ");
    if (scanf("%d", &s->salesAmount) != 1) { rewind(stdin); s->salesAmount = 0; }
    rewind(stdin);

    printf("Payment Method (Online Banking/Cash): ");
    if (fgets(s->paymentMethod, sizeof(s->paymentMethod), stdin) == NULL) s->paymentMethod[0] = '\0';
    L = strlen(s->paymentMethod); if (L && s->paymentMethod[L - 1] == '\n') s->paymentMethod[L - 1] = '\0';

    printf("Shipping Info (Exp: S001): ");
    if (fgets(s->shippingInfo, sizeof(s->shippingInfo), stdin) == NULL) s->shippingInfo[0] = '\0';
    L = strlen(s->shippingInfo); if (L && s->shippingInfo[L - 1] == '\n') s->shippingInfo[L - 1] = '\0';

    printf("Sales Payment (e.g. 10.00): ");
    if (scanf("%lf", &s->salesPayment) != 1) s->salesPayment = 0.0;
    rewind(stdin);

    printf("Enter number of items: ");
    if (scanf("%d", &s->item.numItems) != 1) s->item.numItems = 0;
    rewind(stdin);

    for (int i = 0; i < s->item.numItems; ++i) {
        printf("Item %d - ID: ", i + 1);
        if (scanf("%d", &s->item.itemId) != 1) s->item.itemId = 0;
        rewind(stdin);

        printf("Item %d - Name: ", i + 1);
        if (fgets(s->item.itemName, sizeof(s->item.itemName), stdin) == NULL) s->item.itemName[0] = '\0';
        L = strlen(s->item.itemName); if (L && s->item.itemName[L - 1] == '\n') s->item.itemName[L - 1] = '\0';

        printf("Item %d - Price: ", i + 1);
        if (scanf("%lf", &s->item.itemPrice) != 1) s->item.itemPrice = 0.0;
        rewind(stdin);

        printf("Item %d - Quantity: ", i + 1);
        if (scanf("%d", &s->item.itemQuantity) != 1) s->item.itemQuantity = 0;
        rewind(stdin);
    }
}

void boundary_print_sales(const Sales* arr, int n) {
    if (!arr || n <= 0) {
        printf("No sales orders found.\n");
        return;
    }
    printf("\t\t\t\t\t\t\t        SALES ORDER LIST :)\n");
    printf("=================================================================================================================================================\n");
    printf("Sales ID    Sales Name\t\tSales Description\t\t\t Sales Amount\tPayment Method\t   Shipping Info     Sales Payment\n");
    printf("========    ==========          =================                        ============   ==============     =============     =============\n");
    for (int i = 0; i < n; ++i) {
        printf("%-11d %-19s %-40s %-14d %-18s %-17s %-8.2f\n",
            arr[i].salesId,
            arr[i].salesName,
            arr[i].salesDescription,
            arr[i].salesAmount,
            arr[i].paymentMethod,
            arr[i].shippingInfo,
            arr[i].salesPayment
        );
    }
}