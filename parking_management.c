#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX 50

struct Vehicle {
    char num[20];
    char type[10];

    int day, month, year;
    int hour, minute;
};

struct Vehicle park[MAX];
int total = 0;

// Stats
int carCount = 0, bikeCount = 0;
float totalEarning = 0;

// ================= UTILITY =================
void toLowerCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// ================= SIGNUP =================
void signup() {
    FILE *fp = fopen("users.txt", "a");

    char user[20], pass[20];

    printf("\n===== SIGNUP =====\n");

    printf("Create Username: ");
    scanf("%s", user);

    printf("Create Password: ");
    scanf("%s", pass);

    fprintf(fp, "%s %s\n", user, pass);

    fclose(fp);

    printf("Signup Successful!\n");
}

// ================= LOGIN =================
int login() {
    FILE *fp = fopen("users.txt", "r");

    char user[20], pass[20];
    char u[20], p[20];

    int found = 0;

    if (fp == NULL) {
        printf("No users found! Please signup first.\n");
        return 0;
    }

    printf("\n===== LOGIN =====\n");

    printf("Enter Username: ");
    scanf("%s", user);

    printf("Enter Password: ");
    scanf("%s", pass);

    while (fscanf(fp, "%s %s", u, p) != EOF) {

        if (strcmp(user, u) == 0 &&
            strcmp(pass, p) == 0) {

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found) {
        printf("Login Successful!\n");
        return 1;
    } else {
        printf("Invalid Username or Password!\n");
        return 0;
    }
}

// ================= SAVE REVENUE =================
void saveRevenue(char date[], char type[], float amount) {

    FILE *fp = fopen("revenue.txt", "a");

    fprintf(fp, "%s %s %.2f\n",
            date,
            type,
            amount);

    fclose(fp);
}

// ================= ADD VEHICLE =================
void addVehicle() {

    if (total == MAX) {
        printf("Parking Full!\n");
        return;
    }

    printf("\n===== ADD VEHICLE =====\n");

    printf("Enter Vehicle Number: ");
    scanf("%s", park[total].num);

    printf("Enter Vehicle Type (car/bike): ");
    scanf("%s", park[total].type);

    toLowerCase(park[total].type);

    if (strcmp(park[total].type, "car") != 0 &&
        strcmp(park[total].type, "bike") != 0) {

        printf("Invalid Vehicle Type!\n");
        return;
    }

    printf("Enter Entry Date (DD MM YYYY): ");
    scanf("%d %d %d",
          &park[total].day,
          &park[total].month,
          &park[total].year);

    printf("Enter Entry Time (HH MM in 24-hour format): ");
    scanf("%d %d",
          &park[total].hour,
          &park[total].minute);

    if (strcmp(park[total].type, "car") == 0)
        carCount++;
    else
        bikeCount++;

    total++;

    printf("Vehicle Parked Successfully!\n");
}

// ================= REMOVE VEHICLE =================
void removeVehicle() {

    char num[20];

    int exDay, exMonth, exYear;
    int exHour, exMinute;

    printf("\n===== REMOVE VEHICLE =====\n");

    printf("Enter Vehicle Number: ");
    scanf("%s", num);

    for (int i = 0; i < total; i++) {

        if (strcmp(park[i].num, num) == 0) {

            printf("Enter Exit Date (DD MM YYYY): ");
            scanf("%d %d %d",
                  &exDay,
                  &exMonth,
                  &exYear);

            printf("Enter Exit Time (HH MM in 24-hour format): ");
            scanf("%d %d",
                  &exHour,
                  &exMinute);

            // ENTRY TIME
            struct tm entry = {0};

            entry.tm_mday = park[i].day;
            entry.tm_mon = park[i].month - 1;
            entry.tm_year = park[i].year - 1900;
            entry.tm_hour = park[i].hour;
            entry.tm_min = park[i].minute;

            // EXIT TIME
            struct tm exit = {0};

            exit.tm_mday = exDay;
            exit.tm_mon = exMonth - 1;
            exit.tm_year = exYear - 1900;
            exit.tm_hour = exHour;
            exit.tm_min = exMinute;

            time_t t1 = mktime(&entry);
            time_t t2 = mktime(&exit);

            double diff = difftime(t2, t1);

            if (diff <= 0) {
                printf("Invalid Exit Time!\n");
                return;
            }

            int totalMinutes = diff / 60;

            int hours = totalMinutes / 60;
            int minutes = totalMinutes % 60;

            float bill;

            if (strcmp(park[i].type, "car") == 0) {

                bill = hours * 20;

                if (minutes > 0)
                    bill += 20;

                carCount--;

            } else {

                bill = hours * 10;

                if (minutes > 0)
                    bill += 10;

                bikeCount--;
            }

            totalEarning += bill;

            char exitDate[20];

            sprintf(exitDate,
                    "%02d-%02d-%04d",
                    exDay,
                    exMonth,
                    exYear);

            saveRevenue(exitDate,
                        park[i].type,
                        bill);

            printf("\nVehicle Removed Successfully!\n");

            printf("Parking Duration: %d Hours %d Minutes\n",
                   hours,
                   minutes);

            printf("Total Bill: Rs %.2f\n", bill);

            // SHIFT ARRAY
            for (int j = i; j < total - 1; j++) {
                park[j] = park[j + 1];
            }

            total--;

            return;
        }
    }

    printf("Vehicle Not Found!\n");
}

// ================= DISPLAY VEHICLES =================
void display() {

    if (total == 0) {
        printf("No Vehicles Parked!\n");
        return;
    }

    printf("\n===== PARKED VEHICLES =====\n");

    for (int i = 0; i < total; i++) {

        printf("\nVehicle Number : %s\n",
               park[i].num);

        printf("Vehicle Type   : %s\n",
               park[i].type);

        printf("Entry Date     : %02d-%02d-%04d\n",
               park[i].day,
               park[i].month,
               park[i].year);

        printf("Entry Time     : %02d:%02d\n",
               park[i].hour,
               park[i].minute);
    }
}

// ================= STATS =================
void stats() {

    printf("\n===== PARKING STATS =====\n");

    printf("Cars Parked    : %d\n", carCount);

    printf("Bikes Parked   : %d\n", bikeCount);

    printf("Total Earnings : Rs %.2f\n",
           totalEarning);
}

// ================= DATE WISE REPORT =================
void viewRevenueByDate() {

    FILE *fp = fopen("revenue.txt", "r");

    if (fp == NULL) {
        printf("No Revenue Data Found!\n");
        return;
    }

    char inputDate[20];

    char date[20];
    char type[10];

    float amount;

    float totalRevenue = 0;
    float carRevenue = 0;
    float bikeRevenue = 0;

    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%s", inputDate);

    while (fscanf(fp,
                  "%s %s %f",
                  date,
                  type,
                  &amount) != EOF) {

        if (strcmp(date, inputDate) == 0) {

            totalRevenue += amount;

            if (strcmp(type, "car") == 0)
                carRevenue += amount;

            else if (strcmp(type, "bike") == 0)
                bikeRevenue += amount;
        }
    }

    fclose(fp);

    printf("\n===== REVENUE REPORT =====\n");

    printf("Date          : %s\n", inputDate);

    printf("Total Revenue : Rs %.2f\n",
           totalRevenue);

    printf("Car Revenue   : Rs %.2f\n",
           carRevenue);

    printf("Bike Revenue  : Rs %.2f\n",
           bikeRevenue);
}

// ================= MAIN =================
int main() {

    int choice;

    // LOGIN MENU
    while (1) {

        printf("\n===== PARKING SYSTEM =====\n");

        printf("1. Signup\n");
        printf("2. Login\n");
        printf("3. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {

            signup();

        } else if (choice == 2) {

            if (login())
                break;

        } else if (choice == 3) {

            exit(0);

        } else {

            printf("Invalid Choice!\n");
        }
    }

    // MAIN MENU
    while (1) {

        printf("\n===== MAIN MENU =====\n");

        printf("1. Add Vehicle\n");
        printf("2. Remove Vehicle\n");
        printf("3. Display Vehicles\n");
        printf("4. Show Stats\n");
        printf("5. Date-wise Revenue Report\n");
        printf("6. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addVehicle();
                break;

            case 2:
                removeVehicle();
                break;

            case 3:
                display();
                break;

            case 4:
                stats();
                break;

            case 5:
                viewRevenueByDate();
                break;

            case 6:
                printf("Thank You!\n");
                exit(0);

            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}