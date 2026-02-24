#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#define MASKING_CHAR '*'


// Employee Structure
struct employee {
    char emp_id[15];
    char first_name[15];
    char last_name[15];
    char department[15];
    char designation[15];
    char contact_no[15];
    char gender[15];
    int salary;
};

typedef struct employee employee;


// Record Count
int record_count() {
    FILE *fptr;

    fptr = fopen("employees", "r");
    fseek(fptr, 0, SEEK_END);

    return ftell(fptr) / sizeof(employee);
}


// Create Record
void create_record() {
    system("cls");
    FILE *fptr;
    employee emp;
    fptr = fopen("employees", "a");

    printf("<<< Employee Details >>>");
    printf("\n");
    printf("\n");

    printf("Employee Unique ID: ");
    scanf("%s", emp.emp_id);

    printf("First Name: ");
    scanf("%s", emp.first_name);

    printf("Last Name: ");
    scanf("%s", emp.last_name);

    printf("Department: ");
    scanf("%s", emp.department);

    printf("Designation: ");
    scanf("%s", emp.designation);

    printf("Contact Number: ");
    scanf("%s", emp.contact_no);

    printf("Gender: ");
    scanf("%s", emp.gender);

    printf("Salary: ");
    scanf("%d", &emp.salary);

    fwrite(&emp, sizeof(employee), 1, fptr);
    fclose(fptr);

    printf("\n");
    printf("\n");
    printf("Record created.");
    printf("\n");
    printf("\n");
    printf("Press any key to continue.");
	getch();
    system("cls");
}


// List All Records
void list_all_records() {
    system("cls");
    FILE *fptr;
    employee emp;
    int c = 1;
    fptr = fopen("employees", "r");

    printf("\n");
    printf("---------------------");
    printf("\n");
    printf("| Record Count: %3d |", record_count());
    printf("\n");
    printf("---------------------");
    printf("\n");
    printf("---------------------------------------------------------------------------------------------------------------------------------------------");
    printf("\n");
    printf("|%-3s| %-15s| %-15s| %-15s| %-15s| %-15s| %-15s| %-15s| %-15s|", "SNo", "Employee ID", "First Name", "Last Name", "Department", "Designation", "Contact", "Gender", " Salary");
    printf("\n");
    printf("---------------------------------------------------------------------------------------------------------------------------------------------");

    if (fptr == NULL) {
        printf("\n");
        printf("Error opening file.");
        printf("\n");
        exit(1);
    }

    while (fread(&emp, sizeof(employee), 1, fptr)) {
        printf("\n|%-3d| %-15s| %-15s| %-15s| %-15s| %-15s| %-15s| %-15s| %-15d|", c++, emp.emp_id, emp.first_name, emp.last_name, emp.department, emp.designation, emp.contact_no, emp.gender, emp.salary);
    }

    fclose(fptr);

    printf("\n");
    printf("---------------------------------------------------------------------------------------------------------------------------------------------");
    printf("\n");

    printf("\n");
    printf("\n");
    printf("Press any key to continue.");
	getch();
	main_menu();
    system("cls");
}


// Edit Record
void edit_record() {
    system("cls");
    FILE *fptr1, *fptr2;
    employee emp;
    char fname[15];
    char lname[15];
    char modify;
    int found = 0;

    fptr1 = fopen("employees", "r");
    fptr2 = fopen("emptemp", "w");

	printf("First Name: ");
	scanf("%s", fname);
	printf("Last Name: ");
	scanf("%s", lname);
	fflush(stdin);

	while (fread(&emp, sizeof(employee), 1, fptr1)) {
        if (strcmp(strlwr(emp.first_name), strlwr(fname)) == 0 && strcmp(strlwr(emp.last_name), strlwr(lname)) == 0) {
            found = 1;
            printf("\nEdit Employee ID? <y/n>: ");
            scanf("%c", &modify);
            fflush(stdin);

            if (modify == 'y' || modify == 'Y') {
                printf("New Employee ID: ");
                scanf("%s", emp.emp_id);
                fflush(stdin);
            }

            printf("\nEdit First Name? <y/n>: ");
            scanf("%c", &modify);
            fflush(stdin);

            if (modify == 'y' || modify == 'Y') {
                printf("New First Name: ");
                scanf("%s", emp.first_name);
                fflush(stdin);
            }

            printf("\nEdit Last Name? <y/n>: ");
            scanf("%c", &modify);
            fflush(stdin);

            if (modify == 'y' || modify == 'Y') {
                printf("New Last Name: ");
                scanf("%s", emp.last_name);
                fflush(stdin);
            }

            printf("\nEdit Department? <y/n>: ");
            scanf("%c", &modify);
            fflush(stdin);

            if (modify == 'y' || modify == 'Y') {
                printf("New Department: ");
                scanf("%s", emp.department);
                fflush(stdin);
            }

            printf("\nEdit Designation? <y/n>: ");
            scanf("%c", &modify);
            fflush(stdin);

            if (modify == 'y' || modify == 'Y') {
                printf("New Designation: ");
                scanf("%s", emp.designation);
                fflush(stdin);
            }

            printf("\nEdit Contact Number? <y/n>: ");
            scanf("%c", &modify);
            fflush(stdin);

            if (modify == 'y' || modify == 'Y') {
                printf("New Contact Number: ");
                scanf("%s", emp.contact_no);
                fflush(stdin);
            }

            printf("\nEdit Gender? <y/n>: ");
            scanf("%c", &modify);
            fflush(stdin);

            if (modify == 'y' || modify == 'Y') {
                printf("New Gender: ");
                scanf("%s", emp.gender);
                fflush(stdin);
            }

            printf("\nEdit Emp salary? <y/n>: ");
            scanf("%c", &modify);
            fflush(stdin);

            if (modify == 'y' || modify == 'Y') {
                printf("New Emp salary: ");
                scanf("%d", emp.salary);
                fflush(stdin);
            }


        }

        fwrite(&emp, sizeof(employee), 1, fptr2);
    }

    fclose(fptr1);
    fclose(fptr2);

    if (found == 1) {
        fptr2 = fopen("emptemp", "r");
        fptr1 = fopen("employees", "w");

        while (fread(&emp, sizeof(employee), 1, fptr2))
            fwrite(&emp, sizeof(employee), 1, fptr1);

        printf("\n");
        printf("Record Successfully Modified.");
        printf("\n");
    }
    else {
        printf("\n");
        printf("Record not found.");
        printf("\n");
    }

    fclose(fptr1);
    fclose(fptr2);

    printf("\n");
    printf("\n");
    printf("Press any key to continue.");
	getch();
	main_menu();
    system("cls");
}


// Search Record
void search_record() {
	system("cls");
	FILE *fp;
	employee emp;
	int c, flag = 0;
	fp = fopen("employees", "r");

	if (fp == NULL) {
        printf("\n");
		printf("Error opening file.");
        printf("\n");
		exit(1);
	}

    printf("1. Employee Unique ID");
    printf("\n");
	printf("2. Search By Name");
    printf("\n");
	printf("3. Search By Contact Number");
    printf("\n");
    printf("\n");

	printf("Select [1 or 2]: ");
	scanf("%d", &c);
	fflush(stdin);

	if (c == 1) {
        char ID[15];
        printf("Employee ID: ");
        scanf("%s", ID);
        fflush(stdin);

        while (fread(&emp, sizeof(emp), 1, fp) == 1) {
            if (strcmp(strlwr(emp.emp_id), strlwr(ID)) == 0) {
                flag = 1;
                printf("\n");
                printf("Info about ID no [%s]:", ID);
                printf("\n");
                printf("---------------------------------------------------------------------------------------------------------------------------------");
                printf("\n");
                printf("|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|", "Employee ID", "First Name", "Last Name", "Department", "Designation", "Contact Number", "Gender", "Emp Salary");
                printf("\n");
                printf("---------------------------------------------------------------------------------------------------------------------------------");
                printf("\n");
                printf("|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15d|", emp.emp_id, emp.first_name, emp.last_name, emp.department, emp.designation, emp.contact_no, emp.gender,emp.salary);
                printf("\n");
                printf("---------------------------------------------------------------------------------------------------------------------------------");
                printf("\n");
                break;
            }
		}

		if (flag == 0) {
            printf("\n");
            printf("Record not found.");
            printf("\n");
            fclose(fp);
		}
	}

	if (c == 2) {
        char fname[15], lname[15];
        printf("First Name: ");
        scanf("%s", fname);
        printf("Last Name: ");
        scanf("%s", lname);
        fflush(stdin);

        while (fread(&emp, sizeof(emp), 1, fp) == 1) {
            if (strcmp(strlwr(emp.first_name), strlwr(fname)) == 0 && strcmp(strlwr(emp.last_name), strlwr(lname)) == 0) {
                flag = 1;
                printf("\n");
                printf("Info about [%s %s]:", fname, lname);
                printf("\n");
                printf("---------------------------------------------------------------------------------------------------------------------------------");
                printf("\n");
                printf("|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|", "Employee ID", "First Name", "Last Name", "Department", "Designation", "Contact Number" ,"Gender", "Emp Salary");
                printf("\n");
                printf("---------------------------------------------------------------------------------------------------------------------------------");
                printf("\n");
                printf("|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15d|", emp.emp_id, emp.first_name, emp.last_name, emp.department, emp.designation, emp.contact_no, emp.gender, emp.salary);
                printf("\n");
                printf("---------------------------------------------------------------------------------------------------------------------------------");
                printf("\n");
                break;
            }
		}

		if (flag == 0) {
            printf("\n");
            printf("Record not found.");
            printf("\n");
            fclose(fp);
		}
	}
	else if (c == 3) {
		char phone[15];
		printf("Contact Number: ");
		scanf("%s", phone);

		while (fread(&emp, sizeof(emp), 1, fp) == 1) {
			if (strcmp(phone, emp.contact_no) == 0) {
				flag = 1;
                printf("\n");
				printf("Info about [%s]:", phone);
                printf("\n");
                printf("---------------------------------------------------------------------------------------------------------------------------------");
                printf("\n");
                printf("|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|", "Employee ID", "First Name", "Last Name", "Department", "Designation", "Contact Number", "Gender", "Emp Salary");
                printf("\n");
                printf("---------------------------------------------------------------------------------------------------------------------------------");
                printf("\n");
                printf("|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|%-15d|", emp.emp_id, emp.first_name, emp.last_name, emp.department, emp.designation, emp.contact_no, emp.gender, emp.salary);
                printf("\n");
                printf("---------------------------------------------------------------------------------------------------------------------------------");
                printf("\n");
			    break;
			}
		}

		if (flag == 0) {
            printf("\n");
            printf("Record not found.");
            printf("\n");
            fclose(fp);
		}

	else {
        printf("\n");
		printf("Invalid selection.");
        printf("\n");
		fclose(fp);
	}
	}

    printf("\n");
	printf("Press any key to continue.");
	getch();
	main_menu();
	system("cls");
}


// Employee Pay Roll
void employee_payroll(){
    system("cls");
    FILE *fptr;
    employee emp;
    fptr = fopen("employees", "r");

    printf("<<< Employee Payroll>>>");
    printf("\n");
    printf("\n");

    char ID[15];
    int emp_atd;
    int net_salary;
    int div;
    int flag = 0;

    printf("Employee ID: ");
    scanf("%s", ID);
    fflush(stdin);

    while (fread(&emp, sizeof(emp), 1, fptr) == 1) {
        if (strcmp(strlwr(emp.emp_id), strlwr(ID)) == 0) {
            flag = 1;
            printf("\n");
            printf("Info about ID no [%s]:", ID);
            printf("\n");
            printf("-----------------");
            printf("\n");
            printf("|%-15s|", "Emp Salary");
            printf("\n");
            printf("-----------------");
            printf("\n");
            printf("|%-15d|",emp.salary);
            printf("\n");
            printf("-----------------");
            printf("\n");
            break;
        }
    }

    if (flag == 0) {
        printf("\n");
        printf("Record not found.");
        printf("\n");
        fclose(fptr);
    }

    printf("Enter Employee Attendance: ");
    scanf("%d", &emp_atd);

    if(emp_atd > 30){
        printf("Invalid Input");
    }

    div = emp.salary / 30;

    net_salary = div * emp_atd;

    printf("Net Salary: %d", net_salary);

    printf("\n");
    printf("\n");

    printf("Thank you");

    printf("\n");
    printf("\n");

    printf("\n");
	printf("Press any key to continue.");
	getch();
	main_menu();
	system("cls");


    fclose(fptr);
}

// Delete Record
void delete_record() {
	FILE *fptr1, *fptr2;
	employee emp;
	int flag;

	system("cls");
	fptr1 = fopen("employees", "r");

	if (fptr1 == NULL) {
        printf("\n");
		printf("Error opening file.");
        printf("\n");
	}
	else {
		fptr2 = fopen("emptemp", "w+");

		if (fptr2 == NULL) {
            printf("\n");
            printf("Error opening file.");
            printf("\n");
        }
		else {
			int choice;
			printf("\n");
			printf("1. Delete By ID");
            printf("\n");
			printf("2. Delete By Name");
            printf("\n");
			printf("3. Delete By Contact Number");
            printf("\n");
            printf("\n");
            printf("Select [1 or 2]: ");
			scanf("%d", &choice);

			if (choice == 3) {
				char phone[15];
				printf("Contact Number: ");
				scanf("%s", phone);
				fflush(stdin);

				while (fread(&emp, sizeof(emp), 1, fptr1) == 1) {
					if (strcmp(phone, emp.contact_no) != 0) {
						fwrite(&emp, sizeof(emp), 1, fptr2);
					}
					if (strcmp(phone, emp.contact_no) == 0) {
						flag = 1;
					}
				}
			}

			else if (choice == 2) {
                char fname[15], lname[15];
                printf("First Name: ");
                scanf("%s", fname);
                printf("Last Name: ");
                scanf("%s", lname);
                fflush(stdin);

                while (fread(&emp, sizeof(emp), 1, fptr1) == 1) {
                    if (strcmp(strlwr(emp.first_name), strlwr(fname)) != 0 || strcmp(strlwr(emp.last_name), strlwr(lname)) != 0) {
                        fwrite(&emp, sizeof(emp), 1, fptr2);
                    }
                    if (strcmp(strlwr(emp.first_name), strlwr(fname)) ==0 && strcmp(strlwr(emp.last_name), strlwr(lname)) == 0) {
                        flag = 1;
                    }
                }
            }
            	else if (choice == 1) {
                char fname[15], lname[15], ID[15];
                printf("Employee ID: ");
                scanf("%s", ID);

                fflush(stdin);

                while (fread(&emp, sizeof(emp), 1, fptr1) == 1) {
                    if (strcmp(strlwr(emp.emp_id), strlwr(ID)) != 0) {
                        fwrite(&emp, sizeof(emp), 1, fptr2);
                    }
                    if (strcmp(strlwr(emp.emp_id), strlwr(ID))) {
                        flag = 1;
                    }
                }
            }

            else {
                printf("\n");
                printf("Invalid selection.");
                printf("\n");
                printf("\n");
                printf("Press any key to continue.");
                getch();
                system("cls");
            }

			fclose(fptr1);
			fclose(fptr2);

            if (flag == 1) {
				fptr2 = fopen("emptemp", "r");
				fptr1 = fopen("employees", "w");

				while (fread(&emp, sizeof(employee), 1, fptr2))
					fwrite(&emp, sizeof(employee), 1, fptr1);

                printf("\n");
				printf("Record Deleted Successfully.");
                printf("\n");

			}
			else {
                printf("\n");
				printf("Record not found.");
                printf("\n");
			}

			fclose(fptr2);
			fclose(fptr1);
		}
	}

    printf("\n");
    printf("\n");
	printf("Press any key to continue.");
	getch();
	main_menu();
	system("cls");
}


// Main Menu
int main_menu() {
    int operation = 1;
    system("cls");
    while (operation) {
        printf("--------------------------");
        printf("\n");
        printf("EMPLOYEE MANAGEMENT SYSTEM");
        printf("\n");
        printf("--------------------------");
        printf("\n");
        printf("\n");
        printf("[1]: Create\n");
        printf("[2]: List All Records\n");
        printf("[3]: Edit\n");
        printf("[4]: Search\n");
        printf("[5]: Delete\n");
        printf("[6]: Payroll\n");
        printf("[7]: Exit\n");
        printf("\n");
        printf("Choose Between [1 to 7]: ");
        scanf("%d", &operation);

        switch (operation) {
            case 1:
                create_record();
                break;
            case 2:
                list_all_records();
                break;
            case 3:
                edit_record();
                break;
            case 4:
                search_record();
                break;
            case 5:
                delete_record();
                break;
            case 6:
                employee_payroll();
                break;
            case 7:
            	exit(1);
            	break;
            default:
            	system("cls");
                printf("\n");
            	printf("Invalid selection, choose between [1 to 7] only.");
                printf("\n");
                printf("\n");
                printf("Press any key to continue.");
                getch();
                system("cls");
        }
    }

    return 0;
}


// Main Method
int main() {
    char username[15];
    char password[15];
//    char mc[1];

    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");

    int i = 0;
//    mc[1] = "x";
    char ch;

    while (1) {
        ch = getch();

        if (ch == '\r') {
            password[i] = '\0';
            break;
        }
        else if (ch == '\b' && i > 0) {
            printf("\b \b");
            i--;
        }
        else if (ch != '\b') {
            password[i] = ch;
            i++;
            printf("%c", MASKING_CHAR);
//            printf("%c", mc);
        }
    }

    if (strcmp(username, "admin") == 0 && strcmp(password, "pass") == 0) {
        printf("\nAccess granted.\n");
        main_menu();
    }
    else {
        printf("\nAccess denied.\n");
    }

    getch();

    return 0;
}

