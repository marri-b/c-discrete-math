
#include <stdio.h>

long long C(int n, int k) {
    long long result = 1;
    int i;

    if (k > n)
        return 0;

    if (k > n - k)
        k = n - k;

    for (i = 1; i <= k; i++){
        result = result * (n - i + 1) / i;
    }

    return result;
}

int main(){

    int n, k;
    int ch;
    int a[100];
    int i, j;
    long long number;
    int start;

    printf("Введите N и K через пробел (N - общее количество элементов, K - количество элементов в одном сочетании): ");
    scanf("%d %d", &n, &k);
    printf("1 - Найти сочетание по номеру\n");
    printf("2 - Найти номер по сочетанию\n");
    printf("Выберите пункт: ");
    scanf("%d", &ch);


    if (ch == 1){
        printf("Введите номер сочетания (от 1 до %lld): ", C(n,k));
        scanf("%lld", &number);

        if (number < 1 || number > C(n, k)){
            printf("Неверный номер\n");
            return 0;
        }

        start = 1;
        for (i = 0; i < k; i++){
            for (j = start; j <= n; j++){
                long long count = C(n - j, k - i - 1);
                if (number > count)
                    number = number - count;
                else{
                    a[i] = j;
                    start = j + 1;
                    break;
                }
            }
        }
        for (i = 0; i < k; i++)
            printf("%d ", a[i]);

        printf("\n");
    }


    else if (ch == 2){
        printf("Введите элементы сочетания (через пробел): ");

        for (i = 0; i < k; i++)
            scanf("%d", &a[i]);

        for (i = 0; i < k; i++){
            if (a[i] < 1 || a[i] > n){
                printf("Неверное сочетание\n");
                return 0;
            }
            if (i > 0 && a[i] <= a[i - 1]){
                printf("Неверное сочетание\n");
                return 0;
            }
        }

        number = 1;
        start = 1;
        for (i = 0; i < k; i++){
            for (j = start; j < a[i]; j++){
                number = number + C(n - j, k - i - 1);
            }
            start = a[i] + 1;
        }
        printf("Номер сочетания: %lld\n", number);
    }
    else
        printf("Неверный пункт меню\n");

    return 0;
}
