#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ================= STRUCTURE =================

typedef struct Product {
    int id;
    char name[50];
    float price;
    int qty;
    int low_stock_limit;
    struct Product* next;
} Product;

Product* head = NULL;

// ================= FILE FUNCTIONS =================

void saveProducts() {
    FILE *fp = fopen("products.dat", "w");
    Product *temp = head;

    while (temp != NULL) {
        fprintf(fp, "%d %s %.2f %d %d\n",
                temp->id, temp->name, temp->price, temp->qty, temp->low_stock_limit);
        temp = temp->next;
    }
    fclose(fp);
}

void loadProducts() {
    FILE *fp = fopen("products.dat", "r");
    if (!fp) return;

    Product *temp;
    while (1) {
        temp = (Product*)malloc(sizeof(Product));
        int count = fscanf(fp, "%d %s %f %d %d",
                           &temp->id, temp->name, &temp->price, &temp->qty, &temp->low_stock_limit);
        if (count == 5) {
            temp->next = head;
            head = temp;
        } else if (count == 4) {
            temp->low_stock_limit = 5;
            temp->next = head;
            head = temp;
        } else {
            free(temp);
            break;
        }
    }
    fclose(fp);
}

// ================= PRODUCT FUNCTIONS =================

void addProduct() {
    Product *p = (Product*)malloc(sizeof(Product));

    printf("Enter ID: ");
    scanf("%d", &p->id);
    printf("Enter Name: ");
    scanf("%s", p->name);
    printf("Enter Price: ");
    scanf("%f", &p->price);
    printf("Enter Quantity: ");
    scanf("%d", &p->qty);
    printf("Enter Low Stock Alert Limit: ");
    scanf("%d", &p->low_stock_limit);

    p->next = head;
    head = p;

    saveProducts();
    printf("Product Added Successfully!\n");
}

void viewProducts() {
    Product *temp = head;
    printf("\n--- PRODUCT LIST ---\n");

    while (temp != NULL) {
        printf("ID:%d | Name:%s | Price:%.2f | Qty:%d | Alert at:%d\n",
               temp->id, temp->name, temp->price, temp->qty, temp->low_stock_limit);
        temp = temp->next;
    }
}

void searchProduct() {
    int id;
    printf("Enter Product ID: ");
    scanf("%d", &id);

    Product *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            printf("FOUND -> %s | Price: %.2f | Qty: %d\n",
                   temp->name, temp->price, temp->qty);
            return;
        }
        temp = temp->next;
    }
    printf("Product Not Found!\n");
}

void updateStock() {
    int id, add;
    printf("Enter Product ID: ");
    scanf("%d", &id);

    Product *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Enter quantity to add: ");
            scanf("%d", &add);
            temp->qty += add;

            saveProducts();
            printf("Stock Updated!\n");
            return;
        }
        temp = temp->next;
    }
    printf("Product Not Found!\n");
}

// ================= SALES =================

void lowStockAlert() {
    Product *temp = head;
    int found = 0;
    printf("\n--- LOW STOCK ALERT ---\n");
    while (temp != NULL) {
        if (temp->qty <= temp->low_stock_limit) {
            printf("ALERT: %s (ID:%d) has only %d items left (limit %d)\n",
                   temp->name, temp->id, temp->qty, temp->low_stock_limit);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found) {
        printf("All products are above their low-stock limits.\n");
    }
}

void makeSale() {
    int id, qty;
    printf("Enter Product ID: ");
    scanf("%d", &id);

    Product *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Enter Quantity: ");
            scanf("%d", &qty);

            if (qty > temp->qty) {
                printf("Not Enough Stock!\n");
                return;
            }

            temp->qty -= qty;
            float total = qty * temp->price;

            FILE *fp = fopen("sales.dat", "a");
            fprintf(fp, "%d %s %d %.2f\n", temp->id, temp->name, qty, total);
            fclose(fp);

            saveProducts();

            printf("Sale Successful! Total = %.2f\n", total);
            if (temp->qty <= temp->low_stock_limit) {
                printf("⚠️ Low stock alert: %s now has %d items left.\n", temp->name, temp->qty);
            }
            return;
        }
        temp = temp->next;
    }
    printf("Product Not Found!\n");
}

void salesHistory() {
    FILE *fp = fopen("sales.dat", "r");
    if (!fp) {
        printf("No Sales History Found!\n");
        return;
    }

    int id, qty;
    char name[50];
    float total;

    printf("\n--- SALES HISTORY ---\n");

    while (fscanf(fp, "%d %s %d %f", &id, name, &qty, &total) != EOF) {
        printf("ID:%d | Name:%s | Qty:%d | Total:%.2f\n",
               id, name, qty, total);
    }

    fclose(fp);
}

// ================= MAIN MENU =================

int main() {
    loadProducts();

    int choice;

    while (1) {
        printf("\n===== SMART SHOP SYSTEM =====\n");
        printf("1. Add Product\n");
        printf("2. View Products\n");
        printf("3. Search Product\n");
        printf("4. Update Stock\n");
        printf("5. Make Sale\n");
        printf("6. Sales History\n");
        printf("7. Low Stock Alerts\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addProduct(); break;
            case 2: viewProducts(); break;
            case 3: searchProduct(); break;
            case 4: updateStock(); break;
            case 5: makeSale(); break;
            case 6: salesHistory(); break;
            case 7: lowStockAlert(); break;
            case 8:
                saveProducts();
                exit(0);
            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}
