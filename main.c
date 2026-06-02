#include <stdio.h>
#include <stdlib.h>

#define YES 1
#define NO 0
#define MAXLINE 1000
#define N 10
#define K 3
#define M 4

/* ===== PROTOTYPES ===== */
void task1();
void task2();
void task3();
void task3dop();
void task4();
void task4dop();
void task5();
void task6();
double average_word_length();
void process_line(char buffer[]);

// MAIN
int main()
{
    int choice;

    while (1)
    {
        printf("\n MENU \n");
        printf("1 - Find v2\n");
        printf("2 - Series sum\n");
        printf("3 - Average word length\n");
        printf("4 - Average word length (external function)\n");
        printf("5 - String processing\n");
        printf("6 - String processing with file writing\n");
        printf("7 - Zero negative array elements\n");
        printf("8 - Check matrix rows for geometric progression\n");
        printf("0 - Exit\n");
        printf("Your choice: ");

        scanf("%d", &choice);

        switch (choice)
        {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case 4: task3dop(); break;
            case 5: task4(); break;
            case 6: task4dop(); break;
            case 7: task5(); break;
            case 8: task6(); break;
            case 0: return 0;
            default: printf("Invalid choice\n");
        }
    }
}

// 1
void task1()
{
    float V, v1, t;

    printf("Enter V v1 t: ");
    scanf("%f %f %f", &V, &v1, &t);

    printf("v2 = %f\n", v1 - V / t);
}

// 2
void task2()
{
    int Nn;
    double sum = 0.0;

    printf("Enter N: ");
    scanf("%d", &Nn);

    for (int i = 1; i <= Nn; i++)
        sum += (double)i / ((i + 1) * (i + 1));

    printf("Sum = %.6lf\n", sum);
}

// 3
void task3()
{
    int c;
    int flag = 0, len = 0, sum = 0, count = 0;

    while ((c = getchar()) != '\n');

    printf("Enter text: ");

    while ((c = getchar()) != EOF && c != '\n')
    {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        {
            flag = 1;
            len++;
        }
        else
        {
            if (flag)
            {
                sum += len;
                count++;
                len = 0;
                flag = 0;
            }
        }
    }

    if (flag)
    {
        sum += len;
        count++;
    }

    if (count)
        printf("Average word length: %.2f\n", (double)sum / count);
    else
        printf("No words found\n");
}

// 3 EXTRA
double average_word_length()
{
    int c, flag = 0, len = 0, sum = 0, count = 0;

    while ((c = getchar()) != EOF)
    {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        {
            flag = 1;
            len++;
        }
        else if (flag)
        {
            sum += len;
            count++;
            len = 0;
            flag = 0;
        }
    }

    return count ? (double)sum / count : 0;
}

void task3dop()
{
    printf("Enter text:\n");

    double avg = average_word_length();

    if (avg > 0)
        printf("Average word length: %.2f\n", avg);
    else
        printf("No words found\n");
}

// 4
void process_line(char buffer[])
{
    char c;
    int flag = NO;
    int i = 0, pos = 0, start = 0, len = 0, j;

    do
    {
        c = buffer[i];

        if (c == ' ' || c == '.' || c == ',' || c == '\n' || c == '\0')
        {
            if (flag == YES && len % 2 == 0)
            {
                for (j = start; j < i; j++)
                    buffer[pos++] = buffer[j];
            }

            flag = NO;
            len = 0;
            buffer[pos++] = c;
        }
        else
        {
            if (!flag) start = i;
            flag = YES;
            len++;
        }

        i++;
    } while (c != '\0');
}

void task4()
{
    char line[MAXLINE];

    getchar();
    printf("Enter string: ");
    gets(line);

    process_line(line);
    puts(line);
}

// 4 EXTRA
void task4dop()
{
    FILE *file;
    char line[MAXLINE];
    int i = 0;

    getchar();
    printf("Enter string: ");
    gets(line);

    file = fopen("words.txt", "w");

    if (!file)
    {
        printf("File opening error\n");
        return;
    }

    while (line[i] != '\0')
    {
        fputc(line[i], file);
        i++;
    }

    fclose(file);

    printf("File words.txt created\n");
}

// 5
void task5()
{
    int x[N], i;
    int sumNeg = 0, sumPos = 0;

    printf("Enter 10 numbers:\n");

    for (i = 0; i < N; i++)
        scanf("%d", &x[i]);

    for (i = 0; i < N; i++)
    {
        if (x[i] < 0) sumNeg += -x[i];
        if (x[i] > 0) sumPos += x[i];
    }

    if (sumNeg < sumPos)
        for (i = 0; i < N; i++)
            if (x[i] < 0) x[i] = 0;

    printf("Result: ");

    for (i = 0; i < N; i++)
        printf("%d ", x[i]);

    printf("\n");
}

// 6
void task6()
{
    int x[K][M];
    int i, j, flag;
    double q;

    printf("Enter matrix %dx%d:\n", K, M);

    for (i = 0; i < K; i++)
        for (j = 0; j < M; j++)
            scanf("%d", &x[i][j]);

    for (i = 0; i < K; i++)
    {
        flag = 1;

        if (x[i][0] == 0) flag = 0;
        else
        {
            q = (double)x[i][1] / x[i][0];

            for (j = 1; j < M - 1; j++)
            {
                if (x[i][j] == 0 || (double)x[i][j + 1] / x[i][j] != q)
                {
                    flag = 0;
                    break;
                }
            }
        }

        if (flag)
            printf("Row %d: geometric progression\n", i + 1);
        else
            printf("Row %d: NOT geometric progression\n", i + 1);
    }
}
