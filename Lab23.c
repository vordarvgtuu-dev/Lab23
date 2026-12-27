#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

// Описание структуры узла (по list.h из методички)
struct listitem {
    int number;
    char name[80];
    struct listitem* next;
};

typedef struct listitem* List;

// Интерфейс функций работы со списком (Задание 1)
void initlist(List* head);
bool isempty(List* head);
int length(List head);
void insertfront_num(List* head, int val);
void insertback_num(List* head, int val);
void insertfront_str(List* head, char* str);
void insertback_str(List* head, char* str);
struct listitem* getitem_num(List head, int n);
struct listitem* getitem_str(List head, char* str);
void destroyItem(List* head, List node);
void clear_list(List* head);

// Вспомогательные функции вывода
void print_num_list(List head);
void print_call_stack(List head);

int main() {
    List num_list;
    List call_stack;
    int choice;
    char func_name[80];

    system("chcp 1251 > nul");
    srand((unsigned)time(NULL));

    // ЗАДАНИЕ 2
    printf("ЗАДАНИЕ 2.1 (Вариант 6: 60 элементов)\n");
    initlist(&num_list);

    // Заполняем список 60 случайными целыми числами от -50 до 50
    for (int i = 0; i < 60; i++) {
        int val = rand() % 101 - 50;
        insertback_num(&num_list, val);
    }

    printf("Исходный список (длина = %d):\n", length(num_list));
    print_num_list(num_list);

    // Удаляем первые 3 элемента и считаем их среднее арифметическое
    int sum = 0;
    for (int i = 0; i < 3; i++) {
        if (!isempty(&num_list)) {
            sum += num_list->number;
            destroyItem(&num_list, num_list); // удаляем первый узел
        }
    }
    int avg = sum / 3; // среднее арифметическое первых трёх элементов
    insertback_num(&num_list, avg); // добавляем в конец списка

    printf("\nУдалены первые 3 элемента (сумма = %d, среднее = %d добавлено в конец).\n", sum, avg);
    printf("Список после преобразования (длина = %d):\n", length(num_list));
    print_num_list(num_list);

    clear_list(&num_list);

    // ЗАДАНИЕ 2
    printf("\nЗАДАНИЕ 2.2 (Вариант 6: Стек вызовов функций)\n");
    initlist(&call_stack);

    while (1) {
        printf("\n1 - Добавить вызов функции в конец списка\n");
        printf("2 - Вывести пронумерованный список вызовов с начала\n");
        printf("3 - Удалить вызов функции из начала списка\n");
        printf("0 - Выход\nВаш выбор: ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }
        else if (choice == 1) {
            printf("Введите имя функции (например, calc_y): ");
            scanf("%79s", func_name);
            insertback_str(&call_stack, func_name);
            printf("Функция '%s' добавлена.\n", func_name);
        }
        else if (choice == 2) {
            print_call_stack(call_stack);
        }
        else if (choice == 3) {
            if (isempty(&call_stack)) {
                printf("Список вызовов пуст.\n");
            }
            else {
                printf("Удалён вызов из начала: %s\n", call_stack->name);
                destroyItem(&call_stack, call_stack);
            }
        }
    }

    clear_list(&call_stack);
    return 0;
}

// Инициализация пустого списка
void initlist(List* head) {
    *head = NULL;
}

// Проверка, пуст ли список
bool isempty(List* head) {
    return (*head == NULL);
}

// Подсчёт длины списка
int length(List head) {
    int count = 0;
    List cur = head;
    while (cur != NULL) {
        count++;
        cur = cur->next;
    }
    return count;
}

// Вставка числа в начало списка
void insertfront_num(List* head, int val) {
    List node = (List)malloc(sizeof(struct listitem));
    if (node == NULL) return;
    node->number = val;
    node->name[0] = '\0';
    node->next = *head;
    *head = node;
}

// Вставка числа в конец списка
void insertback_num(List* head, int val) {
    List node = (List)malloc(sizeof(struct listitem));
    if (node == NULL) return;
    node->number = val;
    node->name[0] = '\0';
    node->next = NULL;

    if (*head == NULL) {
        *head = node;
        return;
    }
    List cur = *head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = node;
}

// Вставка строки в начало списка
void insertfront_str(List* head, char* str) {
    List node = (List)malloc(sizeof(struct listitem));
    if (node == NULL) return;
    node->number = 0;
    strcpy(node->name, str);
    node->next = *head;
    *head = node;
}

// Вставка строки в конец списка
void insertback_str(List* head, char* str) {
    List node = (List)malloc(sizeof(struct listitem));
    if (node == NULL) return;
    node->number = 0;
    strcpy(node->name, str);
    node->next = NULL;

    if (*head == NULL) {
        *head = node;
        return;
    }
    List cur = *head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = node;
}

// Поиск узла по числу
struct listitem* getitem_num(List head, int n) {
    List cur = head;
    while (cur != NULL) {
        if (cur->number == n) return cur;
        cur = cur->next;
    }
    return NULL;
}

// Поиск узла по строке
struct listitem* getitem_str(List head, char* str) {
    List cur = head;
    while (cur != NULL) {
        if (strcmp(cur->name, str) == 0) return cur;
        cur = cur->next;
    }
    return NULL;
}

// Удаление заданного узла node из списка
void destroyItem(List* head, List node) {
    if (*head == NULL || node == NULL) return;

    if (*head == node) {
        *head = node->next;
        free(node);
        return;
    }

    List prev = *head;
    while (prev->next != NULL && prev->next != node) {
        prev = prev->next;
    }
    if (prev->next == node) {
        prev->next = node->next;
        free(node);
    }
}

// Полная очистка списка
void clear_list(List* head) {
    while (!isempty(head)) {
        destroyItem(head, *head);
    }
}

// Печать числового списка
void print_num_list(List head) {
    List cur = head;
    int i = 0;
    while (cur != NULL) {
        printf("%4d", cur->number);
        i++;
        if (i % 15 == 0) printf("\n"); // перенос строки каждые 15 чисел для удобства
        cur = cur->next;
    }
    if (i % 15 != 0) printf("\n");
}

// Печать пронумерованного списка вызовов функций
void print_call_stack(List head) {
    if (head == NULL) {
        printf("Список вызовов пуст.\n");
        return;
    }
    List cur = head;
    int idx = 1;
    printf("Стек вызовов функций:\n");
    while (cur != NULL) {
        printf("%d. %s()\n", idx, cur->name);
        idx++;
        cur = cur->next;
    }
}
