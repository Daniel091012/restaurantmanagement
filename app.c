#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100

struct Product {
    int id;
    char name[100];
    int quantity;
    float price;
};

struct Product products[MAX_PRODUCTS];
int product_count = 0;

// Clear buffer
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Check duplicate ID
int isDuplicateID(int id) {
    for (int i = 0; i < product_count; i++) {
        if (products[i].id == id) return 1;
    }
    return 0;
}

void addProduct() {
    if (product_count >= MAX_PRODUCTS) {
        printf("\n[Error] Warehouse is full!\n");
        return;
    }

    struct Product p;
    printf("\n--- Add New Product ---\n");
    
    printf("Enter ID: ");
    if (scanf("%d", &p.id) != 1) {
        printf("[Error] ID must be an integer!\n");
        clearBuffer();
        return;
    }
    if (isDuplicateID(p.id)) {
        printf("[Error] ID %d already exists!\n", p.id);
        return;
    }

    printf("Enter product name: ");
    scanf(" %99[^\n]", p.name); 
    clearBuffer();

    printf("Enter quantity: ");
    if (scanf("%d", &p.quantity) != 1 || p.quantity < 0) {
        printf("[Error] Quantity must be a positive number!\n");
        clearBuffer();
        return;
    }

    printf("Enter price: ");
    if (scanf("%f", &p.price) != 1 || p.price < 0) {
        printf("[Error] Price must be a positive number!\n");
        clearBuffer();
        return;
    }

    products[product_count++] = p;
    printf("=> Added successfully!\n");
}

void displayProducts() {
    if (product_count == 0) {
        printf("\n[Notice] No products in warehouse.\n");
        return;
    }
    printf("\n%-10s %-25s %-10s %-10s\n", "ID", "Name", "Qty", "Price");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < product_count; i++) {
        printf("%-10d %-25s %-10d %-10.2f\n",
               products[i].id, products[i].name,
               products[i].quantity, products[i].price);
    }
}

void updateQuantity() {
    int id, newQty;
    printf("\nEnter ID to update: ");
    if (scanf("%d", &id) != 1) {
        printf("[Error] Invalid ID!\n");
        clearBuffer();
        return;
    }

    for (int i = 0; i < product_count; i++) {
        if (products[i].id == id) {
            printf("Product: %s (Current: %d)\n", products[i].name, products[i].quantity);
            printf("Enter new quantity: ");
            if (scanf("%d", &newQty) == 1 && newQty >= 0) {
                products[i].quantity = newQty;
                printf("=> Updated successfully!\n");
            } else {
                printf("[Error] Invalid quantity!\n");
                clearBuffer();
            }
            return;
        }
    }
    printf("[Error] ID %d not found\n", id);
}

void searchProduct() {
    int id;
    printf("\nEnter ID to search: ");
    if (scanf("%d", &id) != 1) {
        clearBuffer();
        return;
    }

    for (int i = 0; i < product_count; i++) {
        if (products[i].id == id) {
            printf("\nResult: %s | Qty: %d | Price: %.2f\n", 
                   products[i].name, products[i].quantity, products[i].price);
            return;
        }
    }
    printf("[Error] Not found!\n");
}

void calculateTotalValue() {
    float total = 0;
    for (int i = 0; i < product_count; i++) {
        total += products[i].quantity * products[i].price;
    }
    printf("\n=> Total inventory value: %.2f\n", total);
}

void findMax() {
    if (product_count == 0) return;
    int m = 0;
    for (int i = 1; i < product_count; i++) {
        if (products[i].price > products[m].price) m = i;
    }
    printf("\n=> Most expensive product: %s (%.2f)\n", products[m].name, products[m].price);
}

int main() {
    int choice;
    while (1) {
        printf("\n========== INVENTORY MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Product | 2. Display Products | 3. Update Quantity\n");
        printf("4. Search Product | 5. Total Value | 6. Most Expensive\n");
        printf("0. Exit\n-----------------------------------------------\nChoice: ");

        if (scanf("%d", &choice) != 1) {
            printf("[Error] Please enter a number!\n");
            clearBuffer();
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1: addProduct(); break;
            case 2: displayProducts(); break;
            case 3: updateQuantity(); break;
            case 4: searchProduct(); break;
            case 5: calculateTotalValue(); break;
            case 6: findMax(); break;
            default: printf("[Error] Invalid choice!\n");
        }
    }
    return 0;
}
