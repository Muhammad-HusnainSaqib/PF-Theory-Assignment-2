#include <stdio.h>
#include <string.h>

// Function Prototypes
void customerInformation(char a[], char b[]);
void displayInventory(int pC[], int qIS[], int pPP[], int n);
void updateInventory(int pC[], int qIS[], int n, int code, int qty);
void addToCart(int pC[], int qIS[], int pPP[], int n, int cartC[], int cartQ[], int *cartCount);
float totalBill(int cartC[], int cartQ[], int cartCount, int pPP[], int pc[], int n);
void showInvoice(char name[], char cnic[], float bill, float discountedBill);

// Main
int main() {
    char name[20], CNIC[20];
    int productCode[] = {1, 2, 3, 4};
    int quantityInStock[] = {50, 10, 20, 8};
    int pricePerProduct[] = {100, 200, 300, 150};
    int n = 4;

    int cartCodes[10], cartQuantities[10];
    int cartCount = 0;
    char choice;
    int more = 1;

    float discountedTotal, actualTotal;
    int i, j; 

    customerInformation(name, CNIC);
    displayInventory(productCode, quantityInStock, pricePerProduct, n);

    while (more) {
        addToCart(productCode, quantityInStock, pricePerProduct, n, cartCodes, cartQuantities, &cartCount);
        printf("\nAdd more items? (y/n): ");
        scanf(" %c", &choice);
        if (choice == 'n' || choice == 'N')
            more = 0;
    }

    discountedTotal = totalBill(cartCodes, cartQuantities, cartCount, pricePerProduct, productCode, n);

    actualTotal = 0;
    for (i = 0; i < cartCount; i++) {
        for (j = 0; j < n; j++) {
            if (productCode[j] == cartCodes[i]) {
                actualTotal += cartQuantities[i] * pricePerProduct[j];
                break;
            }
        }
    }

    showInvoice(name, CNIC, actualTotal, discountedTotal);

    return 0;
}

// Customer Information
void customerInformation(char a[], char b[]) {
    printf("\nEnter your Name: ");
    scanf(" %[^\n]", a);
    printf("Enter Your CNIC number: ");
    scanf(" %[^\n]", b);
}

// Display Inventory
void displayInventory(int pC[], int qIS[], int pPP[], int n) {
    int i;
    printf("\nProduct Code\tStock\tPrice\n");
    for (i = 0; i < n; i++) {
        printf("%03d\t\t%d\t%d\n", pC[i], qIS[i], pPP[i]);
    }
}

// Update Inventory
void updateInventory(int pC[], int qIS[], int n, int code, int qty) {
    int i;
    for (i = 0; i < n; i++) {
        if (pC[i] == code) {
            qIS[i] -= qty;
            if (qIS[i] < 0)
                qIS[i] = 0;
            break;
        }
    }
}

// Add To Cart
void addToCart(int pC[], int qIS[], int pPP[], int n, int cartC[], int cartQ[], int *cartCount) {
    int code, qty, found = 0;
    int i;

    printf("\nEnter product code to add to cart: ");
    scanf("%d", &code);
    printf("Enter quantity: ");
    scanf("%d", &qty);

    for (i = 0; i < n; i++) {
        if (code == pC[i]) {
            found = 1;
            if (qty <= qIS[i]) {
                cartC[*cartCount] = code;
                cartQ[*cartCount] = qty;
                (*cartCount)++;
                updateInventory(pC, qIS, n, code, qty);
                printf("\nItem added to cart successfully!\n");
            } else {
                printf("\nNot enough stock available! (Available: %d)\n", qIS[i]);
            }
            break;
        }
    }

    if (!found)
        printf("\nInvalid product code!\n");
}

// Total Bill
float totalBill(int cartC[], int cartQ[], int cartCount, int pPP[], int pc[], int n) {
    int i, j;
    float bill = 0;
    char promo[20];

    for (i = 0; i < cartCount; i++) {
        for (j = 0; j < n; j++) {
            if (pc[j] == cartC[i]) {
                bill += cartQ[i] * pPP[j];
                break;
            }
        }
    }

    printf("\nEnter the PromoCode if you have:  ");
    scanf("%s", promo);

    if (strcmp(promo, "Eid2025") == 0) {
        bill = bill - (bill * 0.25);
        printf("\nPromo applied! 25%% discount added.\n");
    } else {
        printf("\nInvalid Promo code\n");
    }

    printf("\nYour Total Bill = %.2f\n", bill);
    return bill;
}

// Show Invoice
void showInvoice(char name[], char cnic[], float bill, float discountedBill) {
    printf("\n\n========== INVOICE ==========");
    printf("\nCustomer Name: %s", name);
    printf("\nCNIC: %s", cnic);
    printf("\n------------------------------");
    printf("\nBill Without Discount: %.2f", bill);
    printf("\nBill After Discount: %.2f", discountedBill);
    printf("\n==============================\n");
}
