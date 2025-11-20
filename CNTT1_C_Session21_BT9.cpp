#include <stdio.h>
#include <string.h>

typedef struct Product {
    int id;
    char name[50];
    float importPrice;
    float exportPrice;
    int stock;
} Product;

void enterProduct(Product *products, int *length, int *currentId) {
    int n;
    printf("Nhap vao so luong san pham muon them : ");
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++) {
        products[i + *length].id = *currentId;
        (*currentId)++;
        printf("Nhap thong tin san pham %d \n", i + 1);
        printf("Nhap ten san pham : ");
        fgets(products[i + *length].name, sizeof(products[i + *length].name), stdin);
        products[i + *length].name[strcspn(products[i + *length].name, "\n")] = 0;

        printf("Nhap gia nhap cua san pham : ");
        scanf("%f", &products[i + *length].importPrice);

        printf("Nhap gia ban san pham : ");
        scanf("%f", &products[i + *length].exportPrice);
        while (getchar() != '\n');

        products[i + *length].stock = 0;
    }
    *length += n;
    printf("Nhap san pham thanh cong !\n");
}

void displayProducts(Product *products, int length) {
    if (length < 1) {
        printf("Danh sach san pham trong !\n");
        return;
    }
    printf("_______________Danh Sach San Pham_______________\n");
    for (int i = 0; i < length; i++) {
        printf("ID : %d | Name : %s | ImportPrice : %.2f | ExportPrice : %.2f | Stock : %d \n",
               products[i].id, products[i].name, products[i].importPrice, products[i].exportPrice, products[i].stock);
    }
}

void addProduct(Product *products, int length, float *revenue) {
    int id, quantity;
    printf("Nhap id muon nhap san pham : ");
    scanf("%d", &id);

    for (int i = 0; i < length; i++) {
        if (products[i].id == id) {
            printf("Nhap so luong san pham : ");
            scanf("%d", &quantity);
            float totalMoney = quantity * products[i].importPrice;
            if (*revenue - totalMoney < 0) {
                printf("Khong du tien nhap san pham \n");
                return;
            } else {
                products[i].stock += quantity;
                *revenue -= totalMoney;
                printf("NHap san pham thanh cong \n");
                return;
            }
        }
    }
    printf("Khong tim thay san pham voi id = %d \n", id);
}

void updateProduct(Product *products, int length) {
    int id;
    printf("Nhap id san pham muon cap nhat : ");
    scanf("%d", &id);
    getchar();
    for (int i = 0; i < length; i++) {
        if (products[i].id == id) {
            printf("Nhap ten san pham : ");
            fgets(products[i].name, sizeof(products[i].name), stdin);
            products[i].name[strcspn(products[i].name, "\n")] = 0;

            printf("Nhap gia nhap cua san pham : ");
            scanf("%f", &products[i].importPrice);

            printf("Nhap gia ban san pham : ");
            scanf("%f", &products[i].exportPrice);

            printf("Cap nhat san pham thanh cong !\n");
            return;
        }
    }
    printf("Khong tim thay san pham voi id = %d \n", id);
}

void sortProduct(Product *products, int length) {
    printf("1. Sap xep gia tang dan \n");
    printf("2. Sap xep gia giam dan \n");
    int choose;
    printf("Nhap lua chon cua ban : ");
    scanf("%d", &choose);

    if (choose == 1) {
        for (int i = 0; i < length - 1; i++) {
            for (int j = i + 1; j < length; j++) {
                if (products[i].exportPrice > products[j].exportPrice) {
                    Product tmp = products[i];
                    products[i] = products[j];
                    products[j] = tmp;
                }
            }
        }
    } else {
        for (int i = 0; i < length - 1; i++) {
            for (int j = i + 1; j < length; j++) {
                if (products[i].exportPrice < products[j].exportPrice) {
                    Product tmp = products[i];
                    products[i] = products[j];
                    products[j] = tmp;
                }
            }
        }
    }
    printf("Sap xep san pham thanh cong \n");
}

void searchProduct(Product *products, int length) {
    char searchName[50];
    printf("Nhap ten san pham muon tim : ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = 0;

    for (int i = 0; i < length; i++) {
        if (strcmp(products[i].name, searchName) == 0) {
            printf("Tim thay san pham : \n");
            printf("ID : %d | Name : %s | ImportPrice : %.2f | ExportPrice : %.2f | Stock : %d \n",
                   products[i].id, products[i].name, products[i].importPrice, products[i].exportPrice, products[i].stock);
            return;
        }
    }
    printf("Khong tim thay san pham : %s \n", searchName);
}

void sellProduct(Product *products, int length, float *revenue) {
    int id, quantity;
    printf("Nhap id san pham muon ban : ");
    scanf("%d", &id);

    for (int i = 0; i < length; i++) {
        if (products[i].id == id) {
            printf("Nhap so luong san pham muon ban : ");
            scanf("%d", &quantity);

            if (products[i].stock - quantity < 0) {
                printf("So luong san pham khong du \n");
                return;
            } else {
                products[i].stock -= quantity;
                float totalMoney = quantity * products[i].exportPrice;
                *revenue += totalMoney;
                printf("Ban san pham thanh cong \n");
                return;
            }
        }
    }
    printf("Khong tim thay san pham co id = %d\n", id);
}

int main() {
    float revenue = 1000000;
    Product products[100];
    int length = 0;
    int currentId = 1;
    int choice = 0;

    do {
        printf("___________________MENU____________________\n");
        printf("1. Nhap so luong va thong tin san pham \n");
        printf("2. Hien thi danh sach san pham \n");
        printf("3. Nhap san pham \n");
        printf("4. Cap nhat thong tin san pham \n");
        printf("5. Sap xep san pham theo gia (tang dan | giam dan) \n");
        printf("6. Tim kiem san pham \n");
        printf("7. Ban san pham \n");
        printf("8. Doanh thu hien tai \n");
        printf("9. Thoat \n");

        printf("Nhap lua chon cua ban : ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                enterProduct(products, &length, &currentId);
                break;
            case 2:
                displayProducts(products, length);
                break;
            case 3:
                addProduct(products, length, &revenue);
                break;
            case 4:
                updateProduct(products, length);
                break;
            case 5:
                sortProduct(products, length);
                break;
            case 6:
                searchProduct(products, length);
                break;
            case 7:
                sellProduct(products, length, &revenue);
                break;
            case 8:
                printf("Doanh thu hien tai : %.2f \n", revenue);
                break;
            case 9:
                printf("Goodbye !!!\n");
                break;
            default:
                printf("Lua chon khong dung \n");
                break;
        }
    } while (choice != 9);

    return 0;
}
