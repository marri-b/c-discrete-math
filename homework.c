# include <stdio.h>

#define N 5

int p[N];

int fact(int n){
    int i, r = 1;
    for (i = 2; i <= n; i++){
        r = r*i;
    }
    return r;
}

void rear_by_num(int k){
    int a[N];
    int i, j, indx, f;
    for (i = 0; i < N; i++){
        a[i] = i+1;
    }
    // printf("a[0]=%d, a[1]=%d, a[2]=%d\n", a[0], a[1], a[2]);
    for (i = 0; i < N; i++){
        f = fact(N - 1 - i);
        indx = k/f;
        k = k%f;
        // printf("i=%d, indx=%d\n", i, indx);
        p[i] = a[indx];

        for (j = indx; j < N - 1 - i; j++){
            a[j] = a[j+1];
        }
    }
}
int per_num() {
    int a[N];
    int i, j, f, indx, k = 0;

    for (i = 0; i < N; i++){
        a[i] = i+1;
    }
    for (i = 0; i < N; i++){
        indx = 0;
        while(a[indx] != p[i])
            indx++;

        f = fact(N - 1 -i);
        k = k + indx * f;

        for (j = indx; j < N - 1 - i; j++){
            a[j] = a[j+1];

        }
    }
    return k;
}

int main(){
    int i, k, ch;

    printf("Что вы хотите сделать?\n");
    printf("1 - По номеру найти перестановку\n");
    printf("2 - По перестановке найти номер\n");
    printf("Ваш выбор: ");
    scanf("%d", &ch);

    if (ch == 1){
        printf("Введите номер перестановки(0..%d): ", fact(N)-1);
        scanf("%d", &k);

        if (k < 0 || k >= fact(N)){
            printf("Такого номера нет\n");
            return 1;
        }

        rear_by_num(k);
        printf("Перестановка: ");
        for (i = 0; i < N; i++){
            printf("%d", p[i]);
        }
        printf("\n");
    }
    else if (ch == 2){
        printf("Введите перестановку из %d чисел через пробел (числа от 1 до %d): ", N, N);
        for (i = 0; i < N; i++) {
            scanf("%d", &p[i]);
        }
        k = per_num();
        printf("Номер этой перестановки: %d\n", k);
    }
    else
        printf("Неверный выбор\n");
    return 0;
}