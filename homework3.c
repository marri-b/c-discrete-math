
#include <stdio.h>

int main(){
    int n, k;
    int vibor;
    int a[20];
    int used[20] = {0};

    long long total = 1;

    printf("Введите количество элементов n: ");
    scanf("%d", &n);

    printf("Введите длину размещения k: ");
    scanf("%d", &k);

    if (n < 1 || n > 20 || k < 1 || k > n){
        printf("Введены некорректные значения!");
        return 0;
    }
    for (int i = 0; i < k; i++){
        total = total * (n - i);
    }

    printf("Выберите действие:\n");
    printf("1. Найти размещение по его номеру\n");
    printf("2. Найти номер по заданному размещению\n");
    printf("Ваш выбор: ");
    scanf("%d", &vibor);

    // размещение по номеру
    if (vibor == 1){
        long long number;

        printf("Введите номер размещения (от 0 до %lld): ", total - 1);
        scanf("%lld", &number);

        if (number < 0 || number >= total){
            printf("Такого номера размещения не существует!");
            return 0;
        }

        for (int i = 0; i < k; i++){
            // колво размещений в одном блоке
            long long block = 1;

            for (int j = 0; j < k - i - 1; j++)
                block = block * (n - i - 1 - j);

            int position = number / block;
            number = number % block;
            int count = 0;

            for (int j = 0; j < n; j++){
                if (used[j] == 0){
                    if (count == position)
                    {
                        a[i] = j + 1;
                        used[j] = 1;
                        break;
                    }

                    count++;
                }
            }

            // printf("%d, %lld\n", position, block);
        }

        for (int i = 0; i < k; i++)
            printf("%d ", a[i]);
        printf("\n");
    }

    else if (vibor == 2){
        printf("Введите элементы размещения (через пробел): \n");
        for (int i = 0; i < k; i++){
            scanf("%d", &a[i]);

            if (a[i] < 1 || a[i] > n || used[a[i] - 1] == 1){
                printf("Размещение некорректно\n");
                return 0;
            }
            used[a[i] - 1] = 1;
        }
        long long number = 0;

        for (int i = 0; i < k; i++){
            long long block = 1;
            for (int j = 0; j < k - i - 1; j++)
                block = block * (n - i - 1 - j);

            int count = 0;

            for (int j = 1; j < a[i]; j++){
                if (used[j - 1] == 0)
                {
                    count++;
                }
            }
            number = number + count * block;
            used[a[i] - 1] = 1;

            // printf("%d, %lld, %d\n", a[i], block, count);
        }

        printf("Номер данного размещения: %lld \n", number);
    }

    else
    {
        printf("Такого пункта нет\n");
    }

    return 0;
}
