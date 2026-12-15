#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <locale.h>

#define MAX_EMP 10

struct point
{
    float x;
    float y;
    char name;
};
typedef struct point Point;

struct date
{
    int day;
    int month;
    int year;
};
typedef struct date Date;

struct employee
{
    char surname[40];
    char name[40];
    char patronymic[40];
    char position[50];
    double salary;
    Date birth_date;
};
typedef struct employee Employee;

int clear_input();
float dist(Point z, Point w);
Point mid_point(Point z, Point w);
int get_quarter(Point z);
int format_centered_star(char *dst, size_t max_len, const char *text, int width);
int format_time_item(char *dst, size_t max_len, struct tm *t, int item);
int filter_may_employees(const Employee src[], int n, Employee dst[]);

int main()
{
    int choice;
    int i;

    Point a, b, u1, u2, mid;
    int q1, q2;

    time_t rawtime;
    struct tm *mytime;
    char msg_buf[120];
    char out_line[160];

    Employee staff[MAX_EMP];
    Employee may_staff[MAX_EMP];
    int emp_count, may_count;

    setlocale(LC_ALL, ".UTF8");

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА (СТРУКТУРЫ ДАННЫХ) =====\n");
        printf("1 - Задание 1 (Точки на плоскости: расстояние, середина, четверть)\n");
        printf("2 - Задание 2 (Системное время struct tm и рамка 80 символов)\n");
        printf("3 - Задание 3 / ДЗ (Вариант 6: сотрудники, родившиеся в мае)\n");
        printf("0 - Выход\n");
        printf("Выберите задание: ");
        if (scanf("%d", &choice) != 1)
        {
            clear_input();
            choice = -1;
        }
        else
        {
            clear_input();
        }

        switch (choice)
        {
        case 1:
            a = (Point){1.0f, 2.0f, 'A'};
            b.name = 'B';
            b.x = 5.0f;
            b.y = -3.0f;

            printf("\nТочка %c (%.1f, %.1f)\n", a.name, a.x, a.y);
            printf("Точка %c (%.1f, %.1f)\n", b.name, b.x, b.y);
            printf("Расстояние между %c и %c: %.3f\n", a.name, b.name, dist(a, b));

            printf("\nВведите имя, X и Y первой точки (например: C 2.5 -4.0): ");
            scanf(" %c %f %f", &u1.name, &u1.x, &u1.y);
            printf("Введите имя, X и Y второй точки (например: D -1.5 6.0): ");
            scanf(" %c %f %f", &u2.name, &u2.x, &u2.y);
            clear_input();

            mid = mid_point(u1, u2);
            printf("Введенные точки: %c (%.1f, %.1f) и %c (%.1f, %.1f)\n", u1.name, u1.x, u1.y, u2.name, u2.x, u2.y);
            printf("Расстояние между ними: %.3f\n", dist(u1, u2));
            printf("Середина отрезка: точка %c (%.2f, %.2f)\n", mid.name, mid.x, mid.y);

            q1 = get_quarter(u1);
            q2 = get_quarter(u2);
            if (q1 > 0)
            {
                printf("Точка %c находится в %d-й координатной четверти.\n", u1.name, q1);
            }
            else
            {
                printf("Точка %c лежит на координатной оси или в начале координат.\n", u1.name);
            }

            if (q2 > 0)
            {
                printf("Точка %c находится в %d-й координатной четверти.\n", u2.name, q2);
            }
            else
            {
                printf("Точка %c лежит на координатной оси или в начале координат.\n", u2.name);
            }
            break;

        case 2:
            rawtime = time(NULL);
            mytime = localtime(&rawtime);

            printf("\n********************************************************************************\n");
            sprintf(msg_buf, "Московское время %02d:%02d:%02d", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
            format_centered_star(out_line, sizeof(out_line), msg_buf, 80);
            printf("%s\n", out_line);

            for (i = 1; i <= 12; i++)
            {
                format_time_item(msg_buf, sizeof(msg_buf), mytime, i);
                format_centered_star(out_line, sizeof(out_line), msg_buf, 80);
                printf("%s\n", out_line);
            }
            printf("********************************************************************************\n");
            break;

        case 3:
            printf("\nВведите количество сотрудников (от 5 до %d): ", MAX_EMP);
            if (scanf("%d", &emp_count) != 1 || emp_count < 5 || emp_count > MAX_EMP)
            {
                clear_input();
                printf("Ошибка: количество сотрудников должно быть от 5 до %d.\n", MAX_EMP);
                break;
            }
            clear_input();

            for (i = 0; i < emp_count; i++)
            {
                printf("\n--- Сотрудник #%d ---\n", i + 1);
                printf("Фамилия: ");
                scanf("%39s", staff[i].surname);
                printf("Имя: ");
                scanf("%39s", staff[i].name);
                printf("Отчество: ");
                scanf("%39s", staff[i].patronymic);
                clear_input();

                printf("Должность: ");
                if (fgets(staff[i].position, sizeof(staff[i].position), stdin) != NULL)
                {
                    size_t plen = strlen(staff[i].position);
                    if (plen > 0 && staff[i].position[plen - 1] == '\n')
                    {
                        staff[i].position[plen - 1] = '\0';
                    }
                }

                printf("Зарплата: ");
                scanf("%lf", &staff[i].salary);

                printf("Дата рождения (день месяц год через пробел, например 15 5 1998): ");
                scanf("%d %d %d", &staff[i].birth_date.day, &staff[i].birth_date.month, &staff[i].birth_date.year);
                clear_input();
            }

            may_count = filter_may_employees(staff, emp_count, may_staff);

            printf("\nСотрудники, родившиеся в мае (месяц 5):\n");
            if (may_count == 0)
            {
                printf("Сотрудников, родившихся в мае, не найдено.\n");
            }
            else
            {
                for (i = 0; i < may_count; i++)
                {
                    printf("%d) %s %s %s | Должность: %s | Зарплата: %.2lf | Дата рождения: %02d.%02d.%04d\n",
                           i + 1,
                           may_staff[i].surname,
                           may_staff[i].name,
                           may_staff[i].patronymic,
                           may_staff[i].position,
                           may_staff[i].salary,
                           may_staff[i].birth_date.day,
                           may_staff[i].birth_date.month,
                           may_staff[i].birth_date.year);
                }
            }
            break;

        case 0:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: неверный пункт меню.\n");
            break;
        }
    } while (choice != 0);

    return 0;
}

int clear_input()
{
    int ch;
    int count = 0;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        count++;
    }
    return count;
}

float dist(Point z, Point w)
{
    float dx = w.x - z.x;
    float dy = w.y - z.y;
    return sqrtf(dx * dx + dy * dy);
}

Point mid_point(Point z, Point w)
{
    Point m;
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    m.name = 'M';
    return m;
}

int get_quarter(Point z)
{
    if (z.x > 0.0f && z.y > 0.0f)
    {
        return 1;
    }
    if (z.x < 0.0f && z.y > 0.0f)
    {
        return 2;
    }
    if (z.x < 0.0f && z.y < 0.0f)
    {
        return 3;
    }
    if (z.x > 0.0f && z.y < 0.0f)
    {
        return 4;
    }
    return 0;
}

int format_centered_star(char *dst, size_t max_len, const char *text, int width)
{
    int char_len = 0;
    for (size_t i = 0; text[i] != '\0'; i++)
    {
        if (((unsigned char)text[i] & 0xC0) != 0x80)
        {
            char_len++;
        }
    }

    int inner_width = width - 2;
    if (char_len > inner_width)
    {
        char_len = inner_width;
    }

    int left_stars = (inner_width - char_len) / 2;
    int right_stars = inner_width - char_len - left_stars;
    size_t pos = 0;

    if (max_len == 0)
    {
        return 0;
    }

    if (pos < max_len - 1)
    {
        dst[pos++] = '*';
    }
    for (int i = 0; i < left_stars && pos < max_len - 1; i++)
    {
        dst[pos++] = '*';
    }
    for (size_t i = 0; text[i] != '\0' && pos < max_len - 1; i++)
    {
        dst[pos++] = text[i];
    }
    for (int i = 0; i < right_stars && pos < max_len - 1; i++)
    {
        dst[pos++] = '*';
    }
    if (pos < max_len - 1)
    {
        dst[pos++] = '*';
    }
    dst[pos] = '\0';

    return (int)pos;
}

int format_time_item(char *dst, size_t max_len, struct tm *t, int item)
{
    const char *weekdays[7] = {
        "Воскресенье", "Понедельник", "Вторник", "Среда", "Четверг", "Пятница", "Суббота"};
    const char *months[12] = {
        "января", "февраля", "марта", "апреля", "мая", "июня",
        "июля", "августа", "сентября", "октября", "ноября", "декабря"};
    const char *roman_months[12] = {
        "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI", "XII"};
    const int days_in_month[12] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int year = t->tm_year + 1900;
    int is_leap = ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
    int m_days = days_in_month[t->tm_mon] + ((t->tm_mon == 1 && is_leap) ? 1 : 0);

    if (max_len == 0)
    {
        return 0;
    }

    switch (item)
    {
    case 1:
        sprintf(dst, "День недели: %s", weekdays[t->tm_wday]);
        break;
    case 2:
        sprintf(dst, "Дата: %02d.%02d.%04d", t->tm_mday, t->tm_mon + 1, year);
        break;
    case 3:
        sprintf(dst, "Дата: %d %s", t->tm_mday, months[t->tm_mon]);
        break;
    case 4:
        sprintf(dst, "Сегодня %d-й день %d года", t->tm_yday + 1, year);
        break;
    case 5:
    {
        int days_to_sun = (7 - t->tm_wday) % 7;
        int rem_hours = (days_to_sun == 0) ? 0 : (days_to_sun * 24 - t->tm_hour);
        int d = rem_hours / 24;
        int h = rem_hours % 24;
        sprintf(dst, "До воскресенья %d дней и %d часов", d, h);
        break;
    }
    case 6:
    {
        int cur_min = t->tm_hour * 60 + t->tm_min;
        int start_min = 8 * 60 + 30;
        int diff = (cur_min >= start_min) ? (cur_min - start_min) : 0;
        sprintf(dst, "С первой пары прошло %d часов %d минут", diff / 60, diff % 60);
        break;
    }
    case 7:
    {
        int rem_m = 11 - t->tm_mon;
        int rem_d = m_days - t->tm_mday;
        sprintf(dst, "До Нового года осталось %d месяцев и %d дней", rem_m, rem_d);
        break;
    }
    case 8:
    {
        int rem_sec = (59 - t->tm_min) * 60 + (60 - t->tm_sec);
        sprintf(dst, "До конца пары %d минут и %d секунд", rem_sec / 60, rem_sec % 60);
        break;
    }
    case 9:
        sprintf(dst, "До конца месяца %d дней, до конца года %d месяцев", m_days - t->tm_mday, 11 - t->tm_mon);
        break;
    case 10:
        sprintf(dst, "Месяц и год: %s %d", roman_months[t->tm_mon], year);
        break;
    case 11:
    {
        const char *season = "зима";
        if (t->tm_mon >= 2 && t->tm_mon <= 4)
        {
            season = "весна";
        }
        else if (t->tm_mon >= 5 && t->tm_mon <= 7)
        {
            season = "лето";
        }
        else if (t->tm_mon >= 8 && t->tm_mon <= 10)
        {
            season = "осень";
        }
        sprintf(dst, "Время года: %s, год: %02d", season, year % 100);
        break;
    }
    case 12:
    {
        const char *s_name = "зимы";
        int s_day = t->tm_mday;
        if (t->tm_mon == 11)
        {
            s_name = "зимы";
            s_day = t->tm_mday;
        }
        else if (t->tm_mon == 0)
        {
            s_name = "зимы";
            s_day = 31 + t->tm_mday;
        }
        else if (t->tm_mon == 1)
        {
            s_name = "зимы";
            s_day = 62 + t->tm_mday;
        }
        else if (t->tm_mon >= 2 && t->tm_mon <= 4)
        {
            s_name = "весны";
            s_day = t->tm_mday + (t->tm_mon > 2 ? 31 : 0) + (t->tm_mon > 3 ? 30 : 0);
        }
        else if (t->tm_mon >= 5 && t->tm_mon <= 7)
        {
            s_name = "лета";
            s_day = t->tm_mday + (t->tm_mon > 5 ? 30 : 0) + (t->tm_mon > 6 ? 31 : 0);
        }
        else
        {
            s_name = "осени";
            s_day = t->tm_mday + (t->tm_mon > 8 ? 30 : 0) + (t->tm_mon > 9 ? 31 : 0);
        }
        sprintf(dst, "Идет %d день %s", s_day, s_name);
        break;
    }
    default:
        dst[0] = '\0';
        break;
    }
    return (int)strlen(dst);
}

int filter_may_employees(const Employee src[], int n, Employee dst[])
{
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        if (src[i].birth_date.month == 5)
        {
            dst[count] = src[i];
            count++;
        }
    }
    return count;
}
