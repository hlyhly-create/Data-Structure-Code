#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 图书信息结构体
typedef struct Book {
    char no[20];     // 书号（ISBN）
    char name[50];   // 书名
    float price;     // 价格
} Book;

// 链表结点结构体
typedef struct LNode {
    Book data;       // 数据域：图书信息
    struct LNode *next; // 指针域：指向下一个结点
} LNode, *LinkList;

// 1. 初始化图书链表（创建空链表）
void InitList(LinkList *L) {
    *L = (LinkList)malloc(sizeof(LNode)); // 头结点
    (*L)->next = NULL;
}

// 2. 尾插法创建图书信息表（输入0 0 0结束）
void CreateList(LinkList L) {
    LNode *p, *q = L; // q指向尾结点
    Book book;
    while (1) {
        // 输入图书信息（书号 书名 价格）
        scanf("%s %s %f", book.no, book.name, &book.price);
        // 输入结束标志：0 0 0
        if (strcmp(book.no, "0") == 0 && strcmp(book.name, "0") == 0 && book.price == 0) {
            break;
        }
        // 创建新结点
        p = (LinkList)malloc(sizeof(LNode));
        p->data = book;
        p->next = NULL;
        // 尾插
        q->next = p;
        q = p;
    }
}

// 3. 统计图书个数
int GetListLength(LinkList L) {
    int len = 0;
    LNode *p = L->next;
    while (p != NULL) {
        len++;
        p = p->next;
    }
    return len;
}

// 4. 输出图书信息表（价格保留2位小数）
void PrintList(LinkList L) {
    LNode *p = L->next;
    while (p != NULL) {
        printf("%s %s %.2f\n", p->data.no, p->data.name, p->data.price);
        p = p->next;
    }
}

// 功能1：创建并输出图书信息表
void Func1() {
    LinkList L;
    InitList(&L);
    printf("功能1：创建图书信息表\n请输入图书信息（书号 书名 价格），输入0 0 0结束：\n");
    CreateList(L);
    int len = GetListLength(L);
    printf("\n输出结果：\n%d\n", len);
    PrintList(L);
    printf("-------------------------\n");
}

// 功能2：修改图书价格（低于均价提20%，高于等于提10%）
void Func2() {
    LinkList L;
    InitList(&L);
    printf("功能2：修改图书价格\n请输入图书信息（书号 书名 价格），输入0 0 0结束：\n");
    CreateList(L);
    int len = GetListLength(L);
    if (len == 0) {
        printf("无图书信息！\n-------------------------\n");
        return;
    }

    // 计算平均价格
    float sum = 0, avg;
    LNode *p = L->next;
    while (p != NULL) {
        sum += p->data.price;
        p = p->next;
    }
    avg = sum / len;

    // 修改价格
    p = L->next;
    while (p != NULL) {
        if (p->data.price < avg) {
            p->data.price *= 1.2; // 提20%
        } else {
            p->data.price *= 1.1; // 提10%
        }
        p = p->next;
    }

    // 输出结果
    printf("\n输出结果：\n%.2f\n", avg);
    printf("%d\n", len);
    PrintList(L);
    printf("-------------------------\n");
}

// 功能3：查找最贵的图书（可能有多本）
void Func3() {
    LinkList L;
    InitList(&L);
    printf("功能3：查找最贵图书\n请输入图书信息（书号 书名 价格），输入0 0 0结束：\n");
    CreateList(L);
    int len = GetListLength(L);
    if (len == 0) {
        printf("无图书信息！\n-------------------------\n");
        return;
    }

    // 找到最高价格
    float maxPrice = 0;
    LNode *p = L->next;
    while (p != NULL) {
        if (p->data.price > maxPrice) {
            maxPrice = p->data.price;
        }
        p = p->next;
    }

    // 统计最贵图书数量并输出
    int count = 0;
    p = L->next;
    while (p != NULL) {
        if (p->data.price == maxPrice) {
            count++;
        }
        p = p->next;
    }

    printf("\n输出结果：\n%d\n", count);
    p = L->next;
    while (p != NULL) {
        if (p->data.price == maxPrice) {
            printf("%s %s %.2f\n", p->data.no, p->data.name, p->data.price);
        }
        p = p->next;
    }
    printf("-------------------------\n");
}

// 功能4：新图书入库（指定位置插入）
void Func4() {
    LinkList L;
    InitList(&L);
    printf("功能4：图书入库\n请输入图书信息（书号 书名 价格），输入0 0 0结束：\n");
    CreateList(L);
    int len = GetListLength(L);

    // 输入插入位置和新图书信息
    int pos;
    Book newBook;
    printf("请输入入库位置序号：");
    scanf("%d", &pos);
    printf("请输入新图书信息（书号 书名 价格）：");
    scanf("%s %s %f", newBook.no, newBook.name, &newBook.price);

    // 检查位置合法性（1~len+1）
    if (pos < 1 || pos > len + 1) {
        printf("\n输出结果：\n抱歉，入库位置非法！\n");
        printf("-------------------------\n");
        return;
    }

    // 找到插入位置的前驱结点
    LNode *p = L;
    for (int i = 1; i < pos; i++) {
        p = p->next;
    }

    // 插入新结点
    LNode *newNode = (LinkList)malloc(sizeof(LNode));
    newNode->data = newBook;
    newNode->next = p->next;
    p->next = newNode;

    // 输出结果
    int newLen = GetListLength(L);
    printf("\n输出结果：\n%d\n", newLen);
    PrintList(L);
    printf("-------------------------\n");
}

// 功能5：旧图书出库（指定位置删除）
void Func5() {
    LinkList L;
    InitList(&L);
    printf("功能5：图书出库\n请输入图书信息（书号 书名 价格），输入0 0 0结束：\n");
    CreateList(L);
    int len = GetListLength(L);
    if (len == 0) {
        printf("无图书信息！\n-------------------------\n");
        return;
    }

    // 输入删除位置
    int pos;
    printf("请输入出库位置序号：");
    scanf("%d", &pos);

    // 检查位置合法性（1~len）
    if (pos < 1 || pos > len) {
        printf("\n输出结果：\n抱歉，出库位置非法！\n");
        printf("-------------------------\n");
        return;
    }

    // 找到删除位置的前驱结点
    LNode *p = L;
    for (int i = 1; i < pos; i++) {
        p = p->next;
    }

    // 删除结点
    LNode *delNode = p->next;
    p->next = delNode->next;
    free(delNode); // 释放内存

    // 输出结果
    int newLen = GetListLength(L);
    printf("\n输出结果：\n%d\n", newLen);
    PrintList(L);
    printf("-------------------------\n");
}

// 功能6：图书去重（按书号去重，保留第一本）
void Func6() {
    LinkList L;
    InitList(&L);
    printf("功能6：图书去重（选做）\n请输入图书信息（书号 书名 价格），输入0 0 0结束：\n");
    CreateList(L);
    int len = GetListLength(L);
    if (len == 0) {
        printf("无图书信息！\n-------------------------\n");
        return;
    }

    // 去重：双重循环遍历，删除重复书号的结点
    LNode *p = L->next; // 基准结点
    while (p != NULL && p->next != NULL) {
        LNode *q = p; // p的前驱结点
        while (q->next != NULL) {
            // 书号重复，删除q->next
            if (strcmp(p->data.no, q->next->data.no) == 0) {
                LNode *delNode = q->next;
                q->next = delNode->next;
                free(delNode);
            } else {
                q = q->next;
            }
        }
        p = p->next;
    }

    // 输出结果
    int newLen = GetListLength(L);
    printf("\n输出结果：\n%d\n", newLen);
    PrintList(L);
    printf("-------------------------\n");
}

// 主菜单（选择功能）
int main() {
    int choice;
    while (1) {
        printf("===== 实验一：图书信息管理系统 =====\n");
        printf("1. 创建并输出图书信息表\n");
        printf("2. 修改图书价格（按均价调整）\n");
        printf("3. 查找最贵的图书\n");
        printf("4. 新图书入库（指定位置）\n");
        printf("5. 旧图书出库（指定位置）\n");
        printf("6. 图书去重（按书号）\n");
        printf("0. 退出程序\n");
        printf("请选择功能（0-6）：");
        scanf("%d", &choice);
        getchar(); // 吸收换行符

        switch (choice) {
            case 1: Func1(); break;
            case 2: Func2(); break;
            case 3: Func3(); break;
            case 4: Func4(); break;
            case 5: Func5(); break;
            case 6: Func6(); break;
            case 0: printf("程序退出！\n"); return 0;
            default: printf("输入错误，请重新选择！\n-------------------------\n");
        }
    }
}
