#include <stdio.h>
#include <Windows.h>
#include <locale.h>

#define NUM_ELEMENTS 10

int arr[NUM_ELEMENTS];
int n = 0;


void printElements();
void keyboardInput();
void oddsX10();
int findMin();
void howManyGT10();
int findLastEven();
int findIndexMin();
int findIndexMax();
void deleteElement(int index);
void insertElement(index, value);


void main() {
    char* locale = setlocale(LC_ALL, "");

    int item;
    do {
        printf("\n");
        printf("------------------------------\n");
        printf("Содержимое массива:");
        printElements();
        printf("Выберите нужную вам операцию:\n");
        printf("1: Ввести с клавиатуры массив\n");
        printf("2: x10 для всех нечетных элементов\n");
        printf("3: Найти минимальный элемент\n");
        printf("4: сколько элементов > 10\n");
        printf("5: x2 для последнего чётного\n");
        printf("6: сколько чётных левее минимального\n");
        printf("7: x10 для нечётных правее минимального\n");
        printf("8: переставить местами min и max\n");
        printf("9: Все четные элементы массива умножить на -1\n");
        printf("10: Все элементы массива имеющие значения меньше 4 заменить на 4\n");
        printf("11: В массиве все нечетные элементы заменить на 1\n");
        printf("12: Все элементы стоящие между максимальным и минимальным увеличить в 10 раз\n");
        printf("13: Удалить заданый элемент\n");
        printf("14: Вставить новый элемент в заданное место\n");
        printf("15: Удалить минимальный элемент\n");
        printf("16: Перед минимальным элементом вставить 0\n"); 
        printf("17: Из массива удалить последний из четных элементов\n");
        printf("\n");
        printf("0: Выйти из программы\n");
        printf("Выбранная операция >>>>>> ");

        scanf_s("%d", &item);

        switch (item) {
        case 1:
            keyboardInput();
            break;

        case 2:
            oddsX10();
            break;

        case 3:
        {
            int min = findMin();
            printf("min = %d\n", min);
        }
        break;

        case 4:
            howManyGT10();
            break;

        case 5:
        {
            int index = findLastEven();
            if (index >= 0) {
                arr[index] *= 2;
            }
        }
        break;

        case 6:
        {
            int index = findIndexMin();
            printf("Индекс минимального элемента = %d\n", index);

            int cnt = 0;
            for (int i = 0; i < index; i++) {
                if (arr[i] % 2 == 0) {
                    cnt++;
                }
            }
            printf("Левее минимального %d четных элементов\n", cnt);
        }
        break;

        case 7:
        {
            int index = findIndexMin();
            printf("Индекс минимального элемента = %d\n", index);

            for (int i = n - 1; i > index; i--) {
                if (arr[i] % 2 == 1) {
                    arr[i] *= 10;
                }
            }
        }
        break;

        case 8:
        {
            int indexMin = findIndexMin();
            printf("Индекс минимального элемента = %d\n", indexMin);
            int indexMax = findIndexMax();
            printf("Индекс максимального элемента = %d\n", indexMax);

            int tmp = arr[indexMin];
            arr[indexMin] = arr[indexMax];
            arr[indexMax] = tmp;
        }
        break;

        case 9:
        {
            for (int i = 0; i < n; i++) {
                if (arr[i] % 2 == 0) {
                    arr[i] *= -1;
                }
            }
        }
        break;

        case 10:
        {
            for (int i = 0; i < n; i++) {
                if (arr[i] < 4) {
                    arr[i] = 4;
                }
            }
        }
        break;

        case 11:
        {
            for (int i = 0; i < n; i++) {
                if (arr[i] %2 == 1) {
                    arr[i] = 1;
                }
            }
        }
        break;

        case 12:
        {
            int indexMin = findIndexMin();
            printf("Индекс минимального элемента = %d\n", indexMin);
            int indexMax = findIndexMax();
            printf("Индекс максимального элемента = %d\n", indexMax);

            for (int i = 0; i < n; i++) {
                if ((i > indexMin && i < indexMax) || 
                    (i < indexMin && i > indexMax)) {
                    arr[i] *= 10;
                }
            }
        }
        break;

        case 13:
        {
            printf("Индекс удаляемого элемента = ");
            int index;
            scanf_s("%d", &index);
            deleteElement(index);
        }
        break;

        case 14:
        {
            printf("Перед каким элементом нужно вставить новый индекс? Индекс = ");
            int index;
            scanf_s("%d", &index);
            printf("Значение, которое нужно вставить = ");
            int value;
            scanf_s("%d", &value);
            insertElement(index, value);
        }
        break;

        case 15:
        {
            int min = findMin();
            printf("min = %d\n", min);
            int indexMin = findIndexMin();
            deleteElement(indexMin);
        }
        break;

        case 16:
        {
            int indexMin = findIndexMin();
            printf("Индекс минимального элемента = %d\n", indexMin);
            insertElement(indexMin, 0);
        }
        break;

        case 17:
        {
            int index = findLastEven();
            printf("Индекс последнего четного = %d\n", index);
            deleteElement(index);
        }
        break;
        }
    } while (item != 0);
}


void printElements() {
    printf("< ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf(">\n");
};
void keyboardInput() {
    printf("n = ");
    scanf_s("%d", &n);

    printf("input %d values: ", n);
    for (int i = 0; i < n; i++) {
        scanf_s("%d", &arr[i]);
    }
};
void oddsX10() {
    for (int i = 0; i < n; i++) {
        if (arr[i] % 2 == 1) {
            arr[i] = arr[i] * 10;
        }
    }
};
int findMin() {
    int min = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
};
void howManyGT10() {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] > 10) {
            count += 1;
        }
    }
    printf("%d больше чем десять", count);
};
int findLastEven() {
    for (int i = n - 1; i > 0 ; i--) {
        if (arr[i] % 2 == 0) {
            return i;
        }
    }
    return -1;
};
int findIndexMin() {
    int min = arr[0];
    int indexMin = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] < min) {
            min = arr[i];
            indexMin = i;
        }
    }
    return indexMin;

};
int findIndexMax() {
    int max = arr[0];
    int indexMax = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
            indexMax = i;
        }
    }
    return indexMax;
};
void deleteElement(int index) {
    for (int i = index; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    n--;
};
void insertElement(index, value) {
    for (int i = n; i > index; i--) {
        arr[i] = arr[i - 1];
    }
    n++;
    arr[index] = value;

};