#include <stdio.h>
#include <string.h>
// declare functions
void addNewBook (int isbns[], char titles[][50],float prices[], int quantities[], int *bookCount);
void processSale(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount);
void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount);

// main
int main(){
int isbns[100];
    char titles[100][50];
    float prices[100];
    int quantities[100];
    int bookCount = 0;
    int choice;

    do {
        printf("\n===== Liberty Books Inventory System =====");
        printf("\n1. Add New Book");
        printf("\n2. Process a Sale");
        printf("\n3. Generate Low-Stock Report");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addNewBook(isbns, titles, prices, quantities, &bookCount);
                break;
            case 2:
                processSale(isbns, titles, prices, quantities, bookCount);
                break;
            case 3:
                generateLowStockReport(isbns, titles, prices, quantities, bookCount);
                break;
            case 4:
                printf("\nExiting program. Goodbye!\n");
                break;
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

//Add new Book
void addNewBook (int isbns[], char titles[][50],float prices[], int quantities[], int *bookCount){
    if(*bookCount >= 100){
        printf("\nInventory Full: ");
        return;
    }
    int isbn,i;
    printf("\nEnter the isbn of the books: ");
    scanf("%d", &isbn);
    for (i = 0; i < *bookCount;i++ ){
        if(isbn == isbns[i]){
            printf("\nBook already present in the array.");
            return;
        }
    }
    isbns[*bookCount] = isbn;
    
    printf("\nEnter the book title: ");
    getchar();
    fgets(titles[*bookCount], sizeof(titles[*bookCount]), stdin);
    titles[*bookCount][strcspn(titles[*bookCount], "\n")] = '\0';
    
    printf("\nEnter the quantities: ");
    scanf("%d", &quantities[*bookCount]);
    
    printf("\nEnter the price: ");
    scanf("%f", &prices[*bookCount]);
    
    (*bookCount)++;
    printf("\nAdded sucessfully");
    return;
}



// Process a Sale
void processSale(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount){
    int isbn, quantity, position = -1,i;
    printf("\n Enter the Isbn of the book: ");
    scanf("%d", &isbn);
    printf("Enter the number of books");
    scanf("%d", &quantity);
    for( i = 0; i< bookCount; i++){
        if (isbns[i] == isbn){
            position = i;
            break;
        }
    }
    if (position == -1) {
    printf("\nError: Book with ISBN %d not found.\n", isbn);
    return;
    }
    if(quantities[position] < quantity){
        printf("\nNot enough books available Only %d in stock.\n", quantities[position]);
    }
    else{
        quantities[position] = quantities[position] - quantity;
        printf("\nSale processed successfully!");
        printf("\nBook: %s", titles[position]);
        printf("\nRemaining stock: %d\n", quantities[position]);
    }
}


// Low Stock Report
void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount){
    int i, count = 0;
    for(i = 0;i < bookCount; i++){
        if(quantities[i] < 5){
            ++count;
            printf("\nBook #%d", count);
            printf("\nTitle: %s", titles[i]);
            printf("\nISBN: %d", isbns[i]);
            printf("\nQuantity: %d", quantities[i]);
            printf("\nPrice: Rs. %.2f\n", prices[i]);
        }
    }
    if(count == 0){
        printf("\n No low stock found");
    }
    else{
        printf("\nReport generated successfully. (%d low-stock books)\n", count);
    }
}
