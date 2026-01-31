#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// consts for number of coffees and coffee adjustments
int currentCapacity = 6;

int baseStrength = 3;
int minStrength = 1;
int maxStrength = 5;

int baseSweetness = 0;
int minSweetness = 0;
int maxSweetness = 3;

int selectedStrength = 3;
int selectedSweetness = 0;

// adjustable coffee structure
struct coffee {
    char name[20];
    double price;
    int strength;
    int sweetness;
};

// coffee constructor
struct coffee customCoffee(char customName[], double customPrice, int l) {
    struct coffee customCoffee;

    // loop for naming coffee char by char
    // for (int i = 0; i < l; i++) {
    // // for (int i = 0; i < sizeof(customName); i++) {
    //     customCoffee.name[i] = customName[i];
    // }

    // customCoffee.name[l] = '\0';
    // // customCoffee.name[sizeof(customName)] = '\0';

    strcpy(customCoffee.name, customName);
    customCoffee.price = customPrice;
    customCoffee.strength = baseStrength;
    customCoffee.sweetness = baseSweetness;

    return customCoffee;
}

// printing list of coffees
void printCoffee(struct coffee coffee[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d. %s Cena: %.2f zł\n",i + 1, coffee[i].name, coffee[i].price);
    }
}

// functions for adjusting coffee. Usage of constant values
void addStrength() {
    if (selectedStrength == maxStrength) {
        selectedStrength = minStrength;
    } else {
        selectedStrength++;
    }
}

void addSugar() {
    if (selectedSweetness == maxSweetness) {
        selectedSweetness = minSweetness;
    } else {
        selectedSweetness++;
    }
}

// declaring coffee menu. If total number of coffees changes, constant capacity variable should also be changed manualy
void coffeeMenu(struct coffee coffeeMenu[]) {
    struct coffee americano = customCoffee("Americano", 5.50, sizeof("Americano"));
    struct coffee espresso = customCoffee("Espresso", 4.00, sizeof("Espresso"));
    struct coffee dopio = customCoffee("Espresso dopio", 5.00, sizeof("Espresso dopio"));
    struct coffee cappucino = customCoffee("Cappucino", 6.00, sizeof("Cappucino"));
    struct coffee flat = customCoffee("Flat white", 6.00, sizeof("Flat white"));
    struct coffee latte = customCoffee("Latte", 7.00, sizeof("Latte"));

    struct coffee tempMenu[] = {americano, espresso, dopio, cappucino, flat, latte};

    for (int i = 0; i < sizeof(tempMenu)/sizeof(tempMenu[0]); i++) {
        coffeeMenu[i] = tempMenu[i];
    }
}

// coffee structure with user adjustments
struct coffee selectCoffee(struct coffee selectedCoffee) {
    selectedCoffee.strength = selectedStrength;
    selectedCoffee.sweetness = selectedSweetness;

    return selectedCoffee;
}

// function managing adding coffees user choose to his cart
void addCoffeeToCart(struct coffee ***cart, int *cartSize, struct coffee coffeeToAdd) {
    *cart = realloc(*cart, (*cartSize + 1) * sizeof(struct coffee*));
    if (*cart == NULL) {
        printf("Błąd alokacji pamięci!\n");
        exit(1);
    }

    struct coffee *newCoffee = malloc(sizeof(struct coffee));
    if (newCoffee == NULL) {
        printf("Błąd alokacji pamięci dla kawy!\n");
        exit(1);
    }
    *newCoffee = coffeeToAdd;

    (*cart)[*cartSize] = newCoffee;
    (*cartSize)++;

    selectedStrength = baseStrength;
    selectedSweetness = baseSweetness;
}

// printing cart with coffee details
void printCart(struct coffee **cart, int cartSize) {
    printf("\nZawartość koszyka:\n");
    for (int i = 0; i < cartSize; i++) {
        printf("%d. %s Moc: %d Cukier: %d Cena: %.2f zł\n", i + 1, cart[i]->name, cart[i]->strength, cart[i]->sweetness, cart[i]->price);
    }
}

// calculating final cart price
void cartPrice(struct coffee **cart, int cartSize) {
    double price = 0;
    for (int i = 0; i < cartSize; i++) {
        price = price + cart[i]->price;
    }

    printf("\nRazem: %.2f zł\n", price);
}

// dev function to test early ideas. Left as work relic
void testCharTab(char tab[50]) {
    char *tempChar = tab;
    printf(tempChar);
    char name[] = "Coffee";
    // char name2[];
    struct coffee coffee0 = customCoffee("coffee 1", 1.00, sizeof("coffee 1"));
    printf("%s\n", coffee0.name);
    int sizeName = sizeof(name);
    char name2[sizeName];
    for (int i = 0; i < sizeName; i++) {
        name2[i] = name[i];
    }
    printf("%s\n", name2);
    int sizeNameElement = sizeof(name[0]);
    int l = sizeof(name) / sizeof(name[0]);
    printf("\nSizeName: %d\nSizeNameElement: %d\nL: %d\n", sizeName, sizeNameElement, l);

    for (int i = 0; i < l; i++) {
        printf("%c", name[i]);
    }
}

int main(void) {
    // initializing list of coffee structures to work on
    struct coffee coffee[currentCapacity];
    // filling list of coffees up with proper function
    coffeeMenu(coffee);
    printf("\nAplikacja automat do kawy w języku C\n");

    // initializing cart
    struct coffee **cart = NULL;
    int cartSize = 0;

    int choice;

    // main logic loop
    do {
        // showing coffee menu for user
        printf("\nDostępne kawy:\n");
        printCoffee(coffee, sizeof(coffee)/sizeof(coffee[0]));
        printf("Moc: %d, Cukier: %d\n", selectedStrength, selectedSweetness);
        // showing choice menu for user
        printf("\nWybierz kawę (1-%d), Dodaj moc (%d), Dodaj cukier (%d), Zakończ zamówienie (%d): ", currentCapacity, currentCapacity + 1, currentCapacity + 2, currentCapacity + 3);
        scanf("%d", &choice);
        if (choice == (currentCapacity + 1)) {
            addStrength();
        } else if (choice == (currentCapacity + 2)) {
            addSugar();
        } else if (choice >= 1 && choice <= currentCapacity) {
            // creating coffee with user adjustments and adding it to cart
            struct coffee selectedCoffee = selectCoffee(coffee[choice - 1]);
            addCoffeeToCart(&cart, &cartSize, selectedCoffee);
        } else if (choice == (currentCapacity + 3)) {
            // order finalization
            printCart(cart, cartSize);
            cartPrice(cart, cartSize);
            printf("\nDziękuję za zamówienie. Smacznego napoju!\n");

            // freeing cart elements memory for next transaction
            for (int i = 0; i < cartSize; i++) {
                free(cart[i]);
            }

            cartSize = 0;

            // loop repeat  
            printf("\nCzy chciałbyś złożyć nowe zamówienie: 1 - tak ?: ");
            scanf("%d", &choice);
            if (choice == 1) {
                choice = currentCapacity + 3;
            } else {
                choice = currentCapacity + 4;
            }
        }
    } while (choice >= 1 && choice <= currentCapacity + 3);

    // freeing cart memory
    free(cart);

    return 0;
}