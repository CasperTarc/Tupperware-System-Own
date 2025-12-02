#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
// yyq
#include "sales.h" 
#pragma warning(disable:4996)

//constant for staff module
#define NUM_OF_STAFF 20
#define PF_RATE 0.06
#define WORKING_DAY 26

//constant for sales module
#define NUM_OF_SALES 1000
#define MAX_NAME_LENGTH 100
#define MAX_DESC_LENGTH 200

//definition of structure (staff)
struct Job {
	char department[30];
	char position[30];
};

struct Hire {
	int date;
	int month;
	int year;
};

typedef struct {
	int id;
	char name[40];
	char gender;
	char email[40];
	char contactNo[12];
	char password[20];
	struct Job job;         //Nested structure
	struct Hire hireDate;   //Nested structure
}Staff;


typedef struct {
	int id;
	char password[20];
}Login;

typedef struct {
	double transport, house, medical;
}Allowance;

typedef struct {
	double basicSalary;
	Allowance allowance;
	double grossSalary;
	double netSalary;
	double incomeTax;
	double providentFund;
}Salary;

//definition of structure (member)
struct Address
{
	int no;
	char jalan[100];
	char city[50];
	int postcode;
	char country[90];

};

struct Address address;

typedef struct
{
	char name[80];
	char id[50];
	char ic[50];
	char gmail[100];
	char contactNo[50];
	struct Address address;  //nested structure

}Member;

Member member;

//definition of structure (sales)
struct Item {
	int itemId;
	char itemName[MAX_NAME_LENGTH];
	double itemPrice;
	int itemQuantity;
	int numItems;
};

// UNCOMMENT YYQ
/* 
typedef struct {
	int salesId;
	char salesName[MAX_NAME_LENGTH];
	char salesDescription[MAX_DESC_LENGTH];
	int salesAmount;
	char paymentMethod[20];
	char shippingInfo[10];
	double salesPayment;
	double price;
	struct Item item;  // Nested structure
} Sales;
*/


//definition of structure (stock)
typedef struct {
	int day;
	int month;
	int year;
} Date;

typedef struct {
	int id;
	char name[50];
	int quantity;
	double price;
	double sellPrice;
	Date dateAdded;
} StockItem;



//declaration of function (All)
int moduleMenu();
int loginMenu();
void displayLogo();

//declaration of function (staff)
void staffMain();
int staffMenu();
void displayStaff(int*);
void addStaff(Staff staff[NUM_OF_STAFF], int*);
void editStaff();
void deleteStaff(int*);
void searchStaff();
void staffReport();
int editSelect();
void reportMenu(int* choice);

//declaration of function (member)
void memberMain();
void addMember();
void searchMember();
void displayMember();
void deleteMember();
void memberPurchaseHistory();
void modifyMember();
int memberMenu();
double calculate(int qty, double price);  //input parameter
char gradeOf(int score);  //input parameter

//declaration of function (sales)
void salesMain();
void displaySalesOrders();
void addSalesOrder();
void editSalesOrder();
void deleteSalesOrder();
void searchSalesOrder();
void salesReport();
double calculate(int qty, double price);  // Input parameter


//declaration of function (stock)
void stockMain();
void displayStock(const char* filename);
void addStock(const char* filename);
void modifyStock();
void deleteStock();
void searchStock();
void reportStock();


//Main function of whole system
void main() {
	int choiceLogin, choiceModule, i, countRecord, login;

	Staff staff[NUM_OF_STAFF];
	FILE* fptr;
	fptr = fopen("staffAcc.bin", "rb");

	if (!fptr) {
		printf("File open error.\n");
		exit(-1);
	}
	i = 0;
	while (fread(&staff[i], sizeof(Staff), 1, fptr)) {
		i++;
	}
	countRecord = i;
	fclose(fptr);
	displayLogo();


	do {
		choiceLogin = loginMenu();
		if (choiceLogin == 1) {
			login = checkLogin(staff);

			if (login == 1) {   //login succesfully
				do {
					choiceModule = moduleMenu();  //After login, staff can choose a module
					switch (choiceModule) {
					case 1:
						staffMain();
						system("cls");
						break;
					case 2:
						memberMain();
						system("cls");
						break;
					case 3:
						salesMain();
						system("cls");
						break;
					case 4:
						stockMain();
						system("cls");
						break;
					case 5:
						printf("You have successfully logout.\n\n");
						break;
					default:
						printf("Invalid option.Please select again.\n");
					}
					printf("\n\n");
				} while (choiceModule != 5);
			}
		}
		else if (choiceLogin == 2) {
			printf("Have A Nice Day ~ ~\n\n");
			exit(-1);
		}
		else {
			printf("Invalid option.Please select again.\n\n");
		}
	} while (choiceLogin != 2); // Exit

	system("pause");
}

void displayLogo() {
	printf("\n\n");
	printf(" ____________    __        __     __________     __________    __________   ________   __       __       __    _____       ________     __________\n");
	printf("|____    ____|  |  |      |  |   |   _____  \\   |   _____  \\  |  ________| |  ____  |  \\ \\     /  \\     / /   / ___ \\     |  ____  |   |  ________|\n");
	printf("     |  |       |  |      |  |   |  |     \\  \\  |  |     \\  \\ | |________  | |____| |   \\ \\   / /\\ \\   / /   / /   \\ \\    | |____| |   | |________ \n");
	printf("     |  |       |  |      |  |   |  |_____/  /  |  |_____/  / |  ________| |     ___|    \\ \\ / /  \\ \\ / /   / /_____\\ \\   |      __|   |  ________|\n");
	printf("     |  |       |  \\______/  |   |   _______/   |   _______/  | |________  |  |\\  \\       \\   /    \\   /   /  _______  \\  |  |\\  \\     | |________ \n");
	printf("     |__|        \\__________/    |__|           |__|          |__________| |__| \\__\\       \\_/      \\_/   /__/       \\__\\ |__| \\__\\    |__________|\n");
	printf("\n\n");
}

int loginMenu() {
	int choice;
	printf("\n===========================================================================================================================================================\n");
	printf("WELCOME TO TUPPERWARE SYSTEM ~\n\n");
	printf("1. Login Staff Account\n");
	printf("2. Exit\n");
	printf("Please select (1-2): ");
	rewind(stdin);
	scanf("%d", &choice);
	printf("\n===========================================================================================================================================================\n");
	return choice;
}

int moduleMenu() {
	int choice;
	printf("====================\n\tMenu\n====================\n\n");
	printf("1. Staff Information\n");
	printf("2. Member Information\n");
	printf("3. Sales Information\n");
	printf("4. Stock Information\n");
	printf("5. Logout\n");
	printf("Please select (1-5): ");
	rewind(stdin);
	scanf("%d", &choice);
	system("cls");
	return choice;
}

//Staff - check login function
int checkLogin(Staff staff[NUM_OF_STAFF]) {
	int checked = 0, j, count;
	Login account;  //user input id and password

	for (count = 2; count >= 0; count--) {
		printf("\nStaff ID : ");
		rewind(stdin);
		scanf("%d", &account.id);
		printf("Password : ");
		rewind(stdin);
		scanf("%s", &account.password);

		for (j = 0; j < 20; j++) {
			if (account.id == staff[j].id) {
				if (strcmp(account.password, staff[j].password) == 0) {
					printf("Successfully login !\n\n\n");
					checked++;
				}
			}
			if (checked == 1)
				break;
		}

		if (checked == 1)
			break;
		else {
			printf("Password and ID not match.\n");
			printf("Please try again. You can try %d more time(s).\n", count);
		}

	}
	//if 3 chances finish ,exit from the program
	if (count < 0) {
		exit(-1);
	}

	return checked;
}

//Staff Main   ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void staffMain() {
	int selection, i, countRecord;
	Staff staff[NUM_OF_STAFF];
	FILE* fptr;
	fptr = fopen("staffAcc.bin", "rb");

	if (!fptr) {
		printf("File open error.\n");
		exit(-1);
	}
	i = 0;
	while (fread(&staff[i], sizeof(Staff), 1, fptr)) {
		i++;
	}
	countRecord = i;
	fclose(fptr);
	do {
		selection = staffMenu();
		switch (selection) {
		case 1:
			displayStaff(&countRecord);
			break;
		case 2:
			addStaff(staff, &countRecord);
			break;
		case 3:
			editStaff();
			break;
		case 4:
			deleteStaff(&countRecord);
			break;
		case 5:
			searchStaff();
			break;
		case 6:
			staffReport();
			break;
		case 7:
			break;
		default:
			printf("Invalid option.Please select again.\n");
		}
	} while (selection != 7);
}

int staffMenu() {
	int input;
	printf("\n\n========================\n  Staff Information\n========================\n\n");
	printf("1.Display staff record\n");
	printf("2.Add new staff record\n");
	printf("3.Edit staff record\n");
	printf("4.Delete staff record\n");
	printf("5.Search staff record\n");
	printf("6.Generate salary report\n");
	printf("7.Back\n");
	printf("Please select (1-7) : ");
	rewind(stdin);
	scanf("%d", &input);
	return input;
}

//function to display menu let user to choose a part to edit
int editSelect() {
	int choice;
	do {
		printf("\nSelect a part to edit : \n");
		printf("1. Name\n");
		printf("2. Gender\n");
		printf("3. Email\n");
		printf("4. Contact No\n");
		printf("5. Position\n");
		printf("6. Department\n");
		printf("7. Hire date\n");
		printf("8. Change password\n");
		printf("9. Edit ALL\n");
		printf("10. Cancel\n");
		printf("Please select (1-10) : ");
		rewind(stdin);
		scanf("%d", &choice);
	} while (choice < 1 || choice > 10);
	printf("\n\n");
	return choice;
}

//Staff - Display function
void displayStaff(int* countStaff) {
	Staff staff;
	int count = 0;
	FILE* fptr;
	fptr = fopen("staffAcc.bin", "rb");

	if (!fptr) {
		printf("File open error.\n");
		exit(-1);
	}

	printf("\n\t\t\t\t\t\t\t\tStaff List\n\n");
	printf("==========================================================================================================================================================\n");
	printf("Staff ID  Name\t\t      Gender  Email\t\t\t\tContact No.\tPosition\t\t\tDepartment\t\tHire Date\n");
	printf("==========================================================================================================================================================\n");


	while (fread(&staff, sizeof(Staff), 1, fptr)) {
		printf("%8d  %-22s %-5c%-30s\t%-12s\t%-24s\t%-20s\t%02d-%02d-%4d\n", staff.id, staff.name, toupper(staff.gender), staff.email, staff.contactNo, staff.job.position, staff.job.department, staff.hireDate.date, staff.hireDate.month, staff.hireDate.year);
		count++;
	}
	*countStaff = count;
	printf("\n | Total %d staff record(s) listed . |\n\n", count);

	fclose(fptr);
}

//Staff - Add function
void addStaff(Staff staff[NUM_OF_STAFF], int* countRecord) {
	char input, confirm;
	int i, pwSpace, staffExist, emailSpace, emailAt, firstno;
	Staff newStaff;
	FILE* pAdd;
	pAdd = fopen("staffAcc.bin", "ab");
	if (!pAdd) {
		printf("File open error.\n");
		exit(-1);
	}

	printf("\n\t\t\t\t\t\t\t Add New Staff\n");
	printf("\t\t\t\t\t\t\t==================\n\n");

	printf("Add new staff ? (Y=Yes) : ");
	rewind(stdin);
	scanf("%c", &input);

	while (toupper(input) == 'Y') {
		//User enter input 

		//check staff exist already or not
		do {
			printf("Staff ID : ");
			rewind(stdin);
			scanf("%d", &newStaff.id);
			staffExist = 0;
			for (i = 0; i < *countRecord; i++) {
				if (newStaff.id == staff[i].id) {
					staffExist = 1;
					printf("Staff already exist.\n");
				}
			}
		} while (staffExist != 0);

		printf("Staff Name : ");
		rewind(stdin);
		gets(newStaff.name);

		printf("Gender(F-Female, M-Male): ");
		rewind(stdin);
		scanf("%c", &newStaff.gender);

		//validation of gender
		while (toupper(newStaff.gender) != 'F' && toupper(newStaff.gender) != 'M') {
			printf("Please select Female or Male only (F for female, M for male).\n");
			printf("Gender(F-Female, M-Male): ");
			rewind(stdin);
			scanf("%c", &newStaff.gender);
		}

		//validation of email
		do {
			emailAt = 0;
			emailSpace = 0;
			printf("Staff email : ");
			rewind(stdin);
			gets(newStaff.email);
			for (i = 0; i < 40; i++) {
				if (newStaff.email[i] == '@')
					emailAt++;
				if (newStaff.email[i] == ' ')
					emailSpace++;
			}
			if (emailAt == 0)
				printf("Email must contain @.\n");
			if (emailSpace > 0)
				printf("Email cannot contain space.\n");

		} while (emailAt == 0 || emailSpace > 0);

		//validation of contact no
		do {
			printf("Contact No : ");
			rewind(stdin);
			scanf("%[^\n]", &newStaff.contactNo);

			firstno = 0;
			if (newStaff.contactNo[0] != '0' || newStaff.contactNo[1] != '1') {
				printf("Contact No must start with 01xxxxxxxx.\n");
				firstno = 1;
			}
		} while (firstno > 0);

		//validation for password( check if contain space or not)
		do {
			printf("Staff password : ");
			rewind(stdin);
			gets(newStaff.password);
			pwSpace = 0;
			for (i = 0; i < 20; i++) {
				if (newStaff.password[i] == ' ') {
					pwSpace++;
					printf("Password cannot contain space.\n");
				}
			}
		} while (pwSpace != 0);

		printf("Staff position : ");
		rewind(stdin);
		gets(newStaff.job.position);
		printf("Staff department : ");
		rewind(stdin);
		gets(newStaff.job.department);

		int scanned;
		do {

			printf("Hire date (dd-mm-yyyy) : ");
			rewind(stdin);
			scanned = scanf("%d-%d-%d", &newStaff.hireDate.date, &newStaff.hireDate.month, &newStaff.hireDate.year);
			if (scanned != 3 || newStaff.hireDate.date < 1 || newStaff.hireDate.date > 31 || newStaff.hireDate.month < 1 || newStaff.hireDate.month > 12 || newStaff.hireDate.year < 1 || newStaff.hireDate.year > 2023) {
				printf("Invalid date.\n");
			}
		} while (scanned != 3 || newStaff.hireDate.date < 1 || newStaff.hireDate.date > 31 || newStaff.hireDate.month < 1 || newStaff.hireDate.month > 12 || newStaff.hireDate.year < 1 || newStaff.hireDate.year > 2023);

		printf("Are you confirm to add this new staff ? (Y=yes) : ");
		rewind(stdin);
		scanf("%c", &confirm);
		if (toupper(confirm) == 'Y') {
			fwrite(&newStaff, sizeof(Staff), 1, pAdd);
			printf("\n | New staff added . |\n\n");
			*countRecord = *countRecord + 1;
		}
		printf("\nAdd new staff ? (Y=Yes) : ");
		rewind(stdin);
		scanf("%c", &input);
	}

	fclose(pAdd);
}

//Staff - Modify function
void editStaff() {
	int i = 0, j, staffCount, staffID, found, space = 0, count = 0, emailSpace, emailAt, firstno, choice, scanned;
	char ans, confirm, oldPassword[20];
	bool stop;
	Staff staff[20];
	Staff edited[20];

	FILE* pEdit, * pEdited;
	pEdit = fopen("staffAcc.bin", "rb");
	if (!pEdit) {
		printf("File open error.\n");
		exit(-1);
	}

	while (fread(&staff[i], sizeof(Staff), 1, pEdit)) {
		i++;
	}
	staffCount = i;

	printf("\n\t\t\t\t\t\t\t Edit Staff\n");
	printf("\t\t\t\t\t\t\t===============\n\n");
	do {
		found = 0;
		stop = false;
		printf("\nEnter staff ID of the staff to be edit : ");
		rewind(stdin);
		scanf("%d", &staffID);

		printf("==========================================================================================================================================================\n");
		printf("Staff ID  Name\t\t      Gender  Email\t\t\t\tContact No.\tPosition\t\t\tDepartment\t\tHire Date\n");
		printf("==========================================================================================================================================================\n");

		for (i = 0; i < staffCount; i++) {
			if (staff[i].id == staffID) {
				found = 1;
				printf("%8d  %-22s %-5c%-30s\t%-12s\t%-24s\t%-20s\t%02d-%02d-%4d\n", staff[i].id, staff[i].name, toupper(staff[i].gender), staff[i].email, staff[i].contactNo, staff[i].job.position, staff[i].job.department, staff[i].hireDate.date, staff[i].hireDate.month, staff[i].hireDate.year);
				printf("\n\n");

				choice = editSelect();
				if (choice != 10) {
					edited[i] = staff[i];
					printf("Staff ID : %d\n", edited[i].id);
				}

				switch (choice) {
				case 1: //Edit name
					printf("Staff Name : ");
					rewind(stdin);
					gets(edited[i].name);
					break;
				case 2:  //Edit gender
					printf("Gender(F-Female, M-Male): ");
					rewind(stdin);
					scanf("%c", &edited[i].gender);
					//validation for gender
					while (toupper(edited[i].gender) != 'F' && toupper(edited[i].gender) != 'M') {
						printf("Please select Female or Male only (F for female, M for male).\n");
						printf("Gender(F-Female, M-Male): ");
						rewind(stdin);
						scanf("%c", &edited[i].gender);
					}
					break;
				case 3:   //Edit email
					//validation of email
					do {
						emailAt = 0;
						emailSpace = 0;
						printf("Staff email : ");
						rewind(stdin);
						gets(edited[i].email);
						for (j = 0; j < 40; j++) {
							if (edited[i].email[j] == '@')
								emailAt++;
							if (edited[i].email[j] == ' ')
								emailSpace++;
						}
						if (!emailAt)
							printf("Email must contain @.\n");
						if (emailSpace > 0)
							printf("Email cannot contain space.\n");
					} while (!emailAt || emailSpace > 0);
					break;
				case 4:  //Edit contact no
					//validation of contact no
					do {
						printf("Contact No : ");
						rewind(stdin);
						gets(edited[i].contactNo);

						firstno = 0;
						if (edited[i].contactNo[0] != '0' || edited[i].contactNo[1] != '1') {
							printf("Contact No must start with 01xxxxxxxx.\n");
							firstno = 1;
						}
					} while (firstno > 0);
					break;
				case 5: //Edit position
					printf("Staff position : ");
					rewind(stdin);
					gets(edited[i].job.position);
					break;
				case 6:  //Edit department
					printf("Staff department : ");
					rewind(stdin);
					gets(edited[i].job.department);
					break;
				case 7:  //Edit hire date
					//validation for hire date
					do {
						scanned = 0;
						printf("Hire date (dd-mm-yyyy) : ");
						rewind(stdin);
						scanned = scanf("%d-%d-%d", &edited[i].hireDate.date, &edited[i].hireDate.month, &edited[i].hireDate.year);
						if (scanned != 3 || edited[i].hireDate.date < 1 || edited[i].hireDate.date > 31 || edited[i].hireDate.month < 1 || edited[i].hireDate.month > 12 || edited[i].hireDate.year < 1 || edited[i].hireDate.year > 2023) {
							printf("Invalid date.\n");
						}
					} while (scanned != 3 || edited[i].hireDate.date < 1 || edited[i].hireDate.date > 31 || edited[i].hireDate.month < 1 || edited[i].hireDate.month > 12 || edited[i].hireDate.year < 1 || edited[i].hireDate.year > 2023);
					break;
				case 8: //Change password must enter old password first
					printf("Enter old password : ");
					rewind(stdin);
					gets(oldPassword);
					if (strcmp(oldPassword, staff[i].password) == 0) {
						printf("Password match. \nEnter new password : ");
						gets(edited[i].password);
					}
					else {
						printf("Password not match. Unable to change password.\n");
						stop = true;
					}

					break;
				case 9:  //Edit ALL
					printf("Staff Name : ");
					rewind(stdin);
					gets(edited[i].name);
					printf("Gender(F-Female, M-Male): ");
					rewind(stdin);
					scanf("%c", &edited[i].gender);
					//validation for gender
					while (toupper(edited[i].gender) != 'F' && toupper(edited[i].gender) != 'M') {
						printf("Please select Female or Male only (F for female, M for male).\n");
						printf("Gender(F-Female, M-Male): ");
						rewind(stdin);
						scanf("%c", &edited[i].gender);
					}
					//validation of email
					do {
						emailAt = 0;
						emailSpace = 0;
						printf("Staff email : ");
						rewind(stdin);
						gets(edited[i].email);
						for (j = 0; j < 40; j++) {
							if (edited[i].email[j] == '@')
								emailAt++;
							if (edited[i].email[j] == ' ')
								emailSpace++;
						}
						if (!emailAt)
							printf("Email must contain @.\n");
						if (emailSpace > 0)
							printf("Email cannot contain space.\n");
					} while (!emailAt || emailSpace > 0);

					//validation of contact no
					do {
						printf("Contact No : ");
						rewind(stdin);
						gets(edited[i].contactNo);

						firstno = 0;
						if (edited[i].contactNo[0] != '0' || edited[i].contactNo[1] != '1') {
							printf("Contact No must start with 01x-xxxxxxx.\n");
							firstno = 1;
						}
					} while (firstno > 0);

					//validation for password( check if contain space or not)
					do {
						printf("Staff password : ");
						rewind(stdin);
						gets(edited[i].password);
						for (int j = 0; j < 20; j++) {
							if (edited[i].password[j] == " ")
								space++;
						}
					} while (space != 0);

					printf("Staff position : ");
					rewind(stdin);
					gets(edited[i].job.position);
					printf("Staff department : ");
					rewind(stdin);
					gets(edited[i].job.department);

					//validation for hire date
					do {

						printf("Hire date (dd-mm-yyyy) : ");
						rewind(stdin);
						scanned = scanf("%d-%d-%d", &edited[i].hireDate.date, &edited[i].hireDate.month, &edited[i].hireDate.year);
						if (scanned != 3 || edited[i].hireDate.date < 1 || edited[i].hireDate.date > 31 || edited[i].hireDate.month < 1 || edited[i].hireDate.month > 12 || edited[i].hireDate.year < 1 || edited[i].hireDate.year > 2023) {
							printf("Invalid date.\n");
						}
					} while (scanned != 3 || edited[i].hireDate.date < 1 || edited[i].hireDate.date > 31 || edited[i].hireDate.month < 1 || edited[i].hireDate.month > 12 || edited[i].hireDate.year < 1 || edited[i].hireDate.year > 2023);
					break;
				case 10:
					stop = true;
					break;
				}
				if (!stop) {
					printf("\nConfirm to update? (Y=Yes) : ");
					rewind(stdin);
					scanf("%c", &confirm);
					if (toupper(confirm) == 'Y') {
						staff[i] = edited[i];
						count++;
						printf("\nEdited record : \n");
						printf("==========================================================================================================================================================\n");
						printf("Staff ID  Name\t\t      Gender  Email\t\t\t\tContact No.\tPosition\t\t\tDepartment\t\tHire Date\n");
						printf("==========================================================================================================================================================\n");
						printf("%8d  %-22s %-5c%-30s\t%-12s\t%-24s\t%-20s\t%02d-%02d-%4d\n\n", staff[i].id, staff[i].name, toupper(staff[i].gender), staff[i].email, staff[i].contactNo, staff[i].job.position, staff[i].job.department, staff[i].hireDate.date, staff[i].hireDate.month, staff[i].hireDate.year);
					}
				}

			}
		}
		if (!found)
			printf("\nNo staff found with staff id = %d.\n", staffID);

		printf("\nAny more record to edit? (Y=Yes) : ");
		rewind(stdin);
		scanf("%c", &ans);
		rewind(stdin);

	} while (toupper(ans) == 'Y');

	fclose(pEdit);

	pEdited = fopen("staffAcc.bin", "wb");
	if (!pEdited) {
		printf("File open error.\n");
		exit(-1);
	}
	for (i = 0; i < staffCount; i++) {
		fwrite(&staff[i], sizeof(Staff), 1, pEdited);
	}
	fclose(pEdited);
	printf("\n | %d staff record(s) edited . |\n\n", count);
}

//Staff - Delete function
void deleteStaff(int* countRecord) {
	int i, staffCount, delStaff, count = 0;
	char ans, confirm;
	Staff staff[20];

	FILE* pDelete, * pDeleted;

	printf("\n\t\t\t\t\t\t\t Delete Staff\n");
	printf("\t\t\t\t\t\t\t================\n\n");

	do {
		i = 0;
		pDelete = fopen("staffAcc.bin", "rb");
		if (!pDelete) {
			printf("File open error.\n");
			exit(-1);
		}
		while (fread(&staff[i], sizeof(Staff), 1, pDelete))
			i++;
		staffCount = i;
		fclose(pDelete);
		printf("Enter staff ID of the staff to be deleted : ");
		rewind(stdin);
		scanf("%d", &delStaff);

		printf("==========================================================================================================================================================\n");
		printf("Staff ID  Name\t\t      Gender  Email\t\t\t\tContact No.\tPosition\t\t\tDepartment\t\tHire Date\n");
		printf("==========================================================================================================================================================\n");
		for (i = 0; i < staffCount; i++) {
			if (staff[i].id == delStaff) {
				count++;
				printf("%8d  %-22s %-5c%-30s\t%-12s\t%-24s\t%-20s\t%02d-%02d-%4d\n\n", staff[i].id, staff[i].name, toupper(staff[i].gender), staff[i].email, staff[i].contactNo, staff[i].job.position, staff[i].job.department, staff[i].hireDate.date, staff[i].hireDate.month, staff[i].hireDate.year);
				printf("\n\n");
			}
		}
		if (count == 0)
			printf("No staff found with staff id = %d.\n", delStaff);
		else {
			printf("Confirm to delete? (Y=Yes) : ");
			rewind(stdin);
			scanf("%c", &confirm);
			if (toupper(confirm) == 'Y') {
				pDeleted = fopen("staffAcc.bin", "wb");
				if (!pDeleted) {
					printf("File open error.\n");
					exit(-1);
				}
				for (i = 0; i < staffCount; i++) {
					if (staff[i].id != delStaff)
						fwrite(&staff[i], sizeof(Staff), 1, pDeleted);
				}
				fclose(pDeleted);
				printf("\n | %d staff record(s) deleted . |\n\n", count);
				*countRecord -= 1;
			}
		}
		printf("Any more staff record to delete? (Y=Yes) : ");
		rewind(stdin);
		scanf("%c", &ans);

	} while (toupper(ans) == 'Y');
}

//Staff - Search function
void searchStaff() {
	int i, id, count = 0, countRecord;

	Staff staff[20];
	FILE* pSearch;
	pSearch = fopen("staffAcc.bin", "rb");
	if (!pSearch) {
		printf("File open error.\n");
		exit(-1);
	}
	i = 0;
	while (fread(&staff[i], sizeof(Staff), 1, pSearch))
		i++;
	countRecord = i;
	printf("\n\t\t\t\t\t\t\t Search Staff\n");
	printf("\t\t\t\t\t\t\t================\n\n");
	printf("Enter staff ID search : ");
	rewind(stdin);
	scanf("%d", &id);

	printf("==========================================================================================================================================================\n");
	printf("Staff ID  Name\t\t      Gender  Email\t\t\t\tContact No.\tPosition\t\t\tDepartment\t\tHire Date\n");
	printf("==========================================================================================================================================================\n");

	for (i = 0; i < countRecord; i++) {
		if (id == staff[i].id) {
			count++;
			printf("%8d  %-22s %-5c%-30s\t%-12s\t%-24s\t%-20s\t%02d-%02d-%4d\n", staff[i].id, staff[i].name, staff[i].gender, staff[i].email, staff[i].contactNo, staff[i].job.position, staff[i].job.department, staff[i].hireDate.date, staff[i].hireDate.month, staff[i].hireDate.year);
			printf("\n\n");
		}
	}
	if (count == 0) {
		printf("No staff found with staff id = %d.\n", id);
	}

	printf("\n | %d staff record(s) found for Staff ID = %d. |\n\n", count, id);

}

//Staff - Reporting function
void staffReport() {
	int i, choice, countRecord = 0;
	double incomeTaxRate;
	Staff staff[NUM_OF_STAFF];
	Salary salary[NUM_OF_STAFF] = { 0.00 };
	int totalWorkingDays[NUM_OF_STAFF] = { 0 };

	FILE* fptr;
	fptr = fopen("staffAcc.bin", "rb");
	if (!fptr) {
		printf("File open error\n");
		exit(-1);
	}

	while (fread(&staff[countRecord], sizeof(Staff), 1, fptr)) {
		countRecord++;
	}
	fclose(fptr);
	do {
		reportMenu(&choice);
		printf("\n");
		if (choice == 1) {
			for (i = 0; i < countRecord; i++) {
				printf("\nBasic salary of staff %d (%s) : RM ", staff[i].id, staff[i].name);
				rewind(stdin);
				scanf("%lf", &salary[i].basicSalary);
				do {
					printf("Total working days of staff %d (%s) in this month (0-26) : ", staff[i].id, staff[i].name);
					rewind(stdin);
					scanf("%d", &totalWorkingDays[i]);
				} while (totalWorkingDays[i] < 0 || totalWorkingDays[i] > 26);


				if (salary[i].basicSalary <= 5000)
					incomeTaxRate = 0;
				else if (salary[i].basicSalary <= 10000)
					incomeTaxRate = 0.02;
				else if (salary[i].basicSalary <= 20000)
					incomeTaxRate = 0.03;
				else
					incomeTaxRate = 0.05;

				salary[i].allowance.transport = salary[i].basicSalary * 0.02;
				salary[i].allowance.house = salary[i].basicSalary * 0.08;
				salary[i].allowance.medical = salary[i].basicSalary * 0.03;

				salary[i].grossSalary = salary[i].basicSalary + salary[i].allowance.transport + salary[i].allowance.house + salary[i].allowance.medical;
				salary[i].incomeTax = salary[i].grossSalary * incomeTaxRate;
				salary[i].providentFund = salary[i].grossSalary * PF_RATE;

				salary[i].netSalary = (salary[i].grossSalary - salary[i].incomeTax - salary[i].providentFund) * totalWorkingDays[i] / WORKING_DAY;

			}
		}

		else if (choice == 2) {
			printf("\n\n\n\t\t\t\t\t\tStaff Salary Report\n");
			printf(" _______________________________________________________________________________________________________________________________________\n");
			printf("|        |                          |            | Total |        Allowance           |            |       Deduction         |          |\n");
			printf("|Staff ID|        Staff Name        |Basic Salary|Working|____________________________|Gross Salary|_________________________|Net Salary|\n");
			printf("|        |                          |    (RM)    |  Days |Transport|House Rent|Medical|    (RM)    |Income Tax|Provident Fund|   (RM)   |\n");
			printf("|________|__________________________|____________|_______|_________|__________|_______|____________|__________|______________|__________|\n");

			for (i = 0; i < countRecord; i++) {
				printf("|%-7d |%-26s|%-12.2f|%-7d|%-9.2f|%-9.2f |%-7.2f|%-12.2f|%-10.2f|%-14.2f|%-10.2f|\n", staff[i].id, staff[i].name, salary[i].basicSalary, totalWorkingDays[i], salary[i].allowance.transport, salary[i].allowance.house, salary[i].allowance.medical, salary[i].grossSalary, salary[i].incomeTax, salary[i].providentFund, salary[i].netSalary);
			}
			printf("|________|__________________________|____________|_______|_________|__________|_______|____________|__________|______________|__________|\n");
			printf("Total number of staff : %d\n\n", countRecord);
		}
		else if (choice == 3)
			break;
		else
			printf("Invalid option.Please select again.\n");
	} while (choice != 3);

}

//Staff - menu to let user to choose enter details or generate report
void reportMenu(int* choice) {
	int input;
	printf("\n=========================\n Staff Salary Report\n=========================\n");
	printf("1. Enter salary details \n");
	printf("2. Generate Salary Report\n");
	printf("3. Back\n");
	printf("Please select (1-3) : ");
	rewind(stdin);
	scanf("%d", &input);
	*choice = input;
	printf("\n\n");
}


//Member Main  /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void memberMain() {
	int choice;
	printf("\n\n=======Welcome to Member Site=========\n\n");
	do
	{
		choice = memberMenu();
		switch (choice)
		{
		case 1:
			searchMember();
			break;
		case 2:
			displayMember();
			break;
		case 3:
			modifyMember();
			break;
		case 4:
			addMember();
			break;
		case 5:
			deleteMember();
			break;
		case 6:
			memberPurchaseHistory();
			break;
		case 7:
			break;
		default:
			printf("Invalid choice, please select again\n");
		}
	} while (choice != 7);
}

int memberMenu()
{
	int choice;
	printf("\n======================\n");
	printf("   Member Site        \n");
	printf("======================\n\n");

	printf("1. Search Member\n");
	printf("2. Display Member\n");
	printf("3. Modify Member\n");
	printf("4. Add Member\n");
	printf("5. Delete Member\n");
	printf("6. Member Purchase Record\n");
	printf("7. Back\n");

	printf("Please select :");
	rewind(stdin);
	scanf("%d", &choice);
	printf("\n\n");
	return choice;
}

//Member - Search function
void searchMember()
{
	int i = 0;
	int j = 0;
	char id[60];
	int count = 0;
	Member member[20];

	FILE* fpSearch;

	fpSearch = fopen("memberData.txt", "r");

	if (!fpSearch)
	{
		printf("Files cannot open....");
		exit(-1);
	}
	printf("\n==================\n");
	printf("  Search Member  \n");
	printf("===================\n");

	printf("Enter member id: ");
	rewind(stdin);
	scanf("%s", &id);

	while (fscanf(fpSearch, "%[^\#]#%[^\#]#%[^\#]#%[^\#]#%[^\#]#%d#%[^\#]#%d#%[^\#]#%[^\n]\n", &member[i].name, &member[i].id, &member[i].ic, &member[i].gmail, &member[i].contactNo,
		&member[i].address.no, &member[i].address.jalan, &member[i].address.postcode, &member[i].address.city, &member[i].address.country) != EOF)
	{
		i++;
	}

	fclose(fpSearch);

	for (j = 0; j < i; j++)
	{
		if (strcmp(member[j].id, id) == 0)
		{
			printf("==========================================================================================================================================================\n");
			printf("Member Name \tMemberID\tIC\t\t\tGmail\t\tContactNo\t\t\tAddress\n");
			printf("==========================================================================================================================================================\n");
			printf("%-15s %5s %20s %24s %16s %8d,%s,%d,%s,%s\n", member[j].name, member[j].id, member[j].ic, member[j].gmail, member[j].contactNo,
				member[j].address.no, member[j].address.jalan, member[j].address.postcode, member[j].address.city, member[j].address.country);
			count++;
		}
	}

	printf("\nThe total search member is %d .", count);
	printf("\n");
}

//Member - display function
void displayMember()
{
	FILE* fp1;

	int count = 0;

	fp1 = fopen("memberData.txt", "r");

	if (fp1 == NULL)
	{
		printf("Files error......");
		exit(-1);
	}

	printf("   Member List  \n");
	printf("==========================================================================================================================================================\n");
	printf("Member Name \tMemberID\tIC\t\t\tGmail\t\tContactNo\t\t\tAddress\n");
	printf("==========================================================================================================================================================\n");


	while (fscanf(fp1, "%[^\#]#%[^\#]#%[^\#]#%[^\#]#%[^\#]#%d#%[^\#]#%d#%[^\#]#%[^\n]\n", &member.name, &member.id, &member.ic, &member.gmail, &member.contactNo,
		&member.address.no, &member.address.jalan, &member.address.postcode, &member.address.city, &member.address.country) != EOF)
	{
		printf("%-15s %5s %20s %24s %16s %8d,%s,%d,%s,%s\n", member.name, member.id, member.ic, member.gmail, member.contactNo,
			member.address.no, member.address.jalan, member.address.postcode, member.address.city, member.address.country);
		count++;
	}

	printf("\nThe total list of member is %d\n\n", count);

	fclose(fp1);
}

//Member - modify function
void modifyMember()
{
	FILE* fpmodify, * fpModify;
	Member member[20];
	Member modify[20];

	int i = 0, j, found = 0, count = 0;
	int emailSpace, emailAt, memberCount;
	char memberId[20];
	char confirm, ans;


	fpmodify = fopen("memberData.txt", "r");

	if (!fpmodify)
	{
		printf("Files cannot open....");
		exit(-1);
	}

	printf("\n\nModify Staff\n");
	printf("================\n");

	while (fscanf(fpmodify, "%[^\#]#%[^\#]#%[^\#]#%[^\#]#%[^\#]#%d#%[^\#]#%d#%[^\#]#%[^\n]\n", &member[i].name, &member[i].id, &member[i].ic, &member[i].gmail, &member[i].contactNo,
		&member[i].address.no, &member[i].address.jalan, &member[i].address.postcode, &member[i].address.city, &member[i].address.country) != EOF)
	{
		i++;
	}
	memberCount = i;

	do
	{
		printf("\nEnter member ID for edit: ");
		rewind(stdin);
		scanf("%s", &memberId);
		printf("\n\n==========================================================================================================================================================\n");
		printf("Member Name \tMemberID\tIC\t\t\tGmail\t\tContactNo\t\t\tAddress\n");
		printf("==========================================================================================================================================================\n");

		for (i = 0; i < memberCount; i++)
		{
			if (strcmp(member[i].id, memberId) == 0)
			{
				found = 1;
				printf("%-15s %5s %20s %24s %16s %8d,%s,%d,%s,%s\n", member[i].name, member[i].id, member[i].ic, member[i].gmail, member[i].contactNo,
					member[i].address.no, member[i].address.jalan, member[i].address.postcode, member[i].address.city, member[i].address.country);

				strcpy(modify[i].id, member[i].id);
				printf("\n\nMember ID : %s\n", modify[i].id);

				printf("\nUpdate Your Member IC: ");
				rewind(stdin);
				scanf("%[^\n]", &modify[i].ic);

				printf("Member Name:");
				rewind(stdin);
				scanf("%[^\n]", &modify[i].name);

				//validation of gmail
				do
				{
					emailAt = 0;
					emailSpace = 0;
					printf("Memeber Email(with @): ");
					rewind(stdin);
					scanf("%[^\n]", &modify[i].gmail);

					for (j = 0; j < 40; j++)
					{
						if (modify[i].gmail[j] == '@')
							emailAt++;
						if (modify[i].gmail[j] == ' ')
							emailSpace++;
					}
					if (!emailAt)
						printf("Email must contain @.\n");
					if (emailSpace > 0)
						printf("Email cannot contain space.\n");

				} while (!emailAt || emailSpace > 0);


				printf("Memeber Contact No (xxx-xxxxxxxx) : ");
				rewind(stdin);
				scanf("%[^\n]", &modify[i].contactNo);

				printf("\n\nUpdate Address Below\n");
				printf("==================================\n");

				printf("Memeber Address No: ");
				rewind(stdin);
				scanf("%d", &modify[i].address.no);

				printf("Memeber Address Jalan: ");
				rewind(stdin);
				scanf("%[^\n]", &modify[i].address.jalan);

				printf("Memeber Address Postcode: ");
				rewind(stdin);
				scanf("%d", &modify[i].address.postcode);

				printf("Memeber Address City: ");
				rewind(stdin);
				scanf("%[^\n]", &modify[i].address.city);

				printf("Memeber Address Country: ");
				rewind(stdin);
				scanf("%[^\n]", &modify[i].address.country);

				printf("\nConfirm Modify (Y=YES) : ");
				rewind(stdin);
				scanf("%c", &confirm);

				//validation check
				if (toupper(confirm) == 'Y')
				{
					member[i] = modify[i];
					count++;
					printf("\nEdited record : \n");
					printf("==========================================================================================================================================================\n");
					printf("Member Name \tMemberID\tIC\t\t\tGmail\t\tContactNo\t\t\tAddress\n");
					printf("==========================================================================================================================================================\n");
					printf("%-15s %5s %20s %24s %16s %8d,%s,%d,%s,%s\n", member[i].name, member[i].id, member[i].ic, member[i].gmail, member[i].contactNo,
						member[i].address.no, member[i].address.jalan, member[i].address.postcode, member[i].address.city, member[i].address.country);
				}
			}
		}
		if (!found)
			printf("No member found with staff id = %s.\n", memberId);

		printf("\nAny more record to edit? (Y=Yes) : ");
		rewind(stdin);
		scanf("%c", &ans);

	} while (toupper(ans) == 'Y');

	fclose(fpmodify);

	fpModify = fopen("memberData.txt", "w");
	if (!fpModify)
	{
		printf("Files cannot open...");
		exit(-1);
	}

	for (i = 0; i < memberCount; i++)
	{
		fprintf(fpModify, "%s#%s#%s#%s#%s#%d#%s#%d#%s#%s\n",
			member[i].name, member[i].id, member[i].ic, member[i].gmail, member[i].contactNo,
			member[i].address.no, member[i].address.jalan, member[i].address.postcode, member[i].address.city, member[i].address.country);

	}
	fclose(fpModify);
	printf("The total member record is %d\n\n", count);
}


//Member - add function
void addMember()
{
	char add, confirm;
	int count = 0, emailSpace, emailAt, j;

	FILE* fp4;

	fp4 = fopen("memberData.txt", "a");

	if (!fp4)
	{
		printf("Files cannot open......");
		exit(-1);
	}

	printf("\n\n     Add Member     \n");
	printf("=========================\n");

	printf("\nWant to add Member (Y=YES N=NO): ");
	rewind(stdin);
	scanf("%c", &add);


	while (toupper(add) == 'Y')
	{
		//input new member name
		printf("\nEnter new member name: ");
		rewind(stdin);
		scanf("%[^\n]", &member.name);


		//input new member id
		printf("Enter new member id (M???) : ");
		rewind(stdin);
		scanf("%[^\n]", &member.id);


		//input new member ic
		printf("Enter new member ic (XXXX-XX-XXXX) : ");
		rewind(stdin);
		scanf("%[^\n]", &member.ic);

		//gmail validation check
		do
		{
			emailAt = 0;
			emailSpace = 0;
			//input new member gmail
			printf("Enter new member gmail(with @):  ");
			rewind(stdin);
			scanf("%s", &member.gmail);
			for (j = 0; j < 40; j++) {
				if (member.gmail[j] == '@')
					emailAt++;
				if (member.gmail[j] == ' ')
					emailSpace++;
			}
			if (!emailAt)
				printf("Email must contain @.\n");
			if (emailSpace > 0)
				printf("Email cannot contain space.\n");
		} while (!emailAt || emailSpace > 0);


		//input new member contact no
		printf("Enter new member contact No (XXX-XXXXXXXX) : ");
		rewind(stdin);
		scanf("%[^\n]", &member.contactNo);


		printf("\nEnter Address Detail Below\n");
		printf("=================================\n");
		//input new member Address no
		printf("Enter No: ");
		rewind(stdin);
		scanf("%d", &member.address.no);

		//input new member Address jalan
		printf("Enter jalan: ");
		rewind(stdin);
		gets(member.address.jalan);


		//input new member Address postcode
		printf("Enter Postcode: ");
		rewind(stdin);
		scanf("%d", &member.address.postcode);

		//input new member Address city
		printf("Enter city: ");
		rewind(stdin);
		gets(member.address.city);


		//input new member Address postcode
		printf("Enter country: ");
		rewind(stdin);
		scanf("%[^\n]", &member.address.country);


		//Add new member confirmation
		printf("\nAre you sure want to add this new member?(Y=Yes N=No): ");
		rewind(stdin);
		scanf("%c", &confirm);

		if (toupper(confirm) == 'Y')
		{
			fprintf(fp4, "%s#%s#%s#%s#%s#%d#%s#%d#%s#%s\n",
				member.name, member.id, member.ic, member.gmail, member.contactNo,
				member.address.no, member.address.jalan, member.address.postcode, member.address.city, member.address.country);
			printf("\nNew member is successfully add on\n");
			count++;
		}

		printf("\nStill Want to add member (Y=YES N=NO): ");
		rewind(stdin);
		scanf("%c", &add);

	}

	printf("\nThe total number of new member add on is %d\n\n", count);

	fclose(fp4);

}

//Member - delete function
void deleteMember()
{
	int i = 0, deleteCount, count = 0;
	char deleteId[20], choice, ans;
	Member member[80];

	FILE* fpdelete, * fpDelete;

	fpdelete = fopen("memberData.txt", "r");

	if (!fpdelete)
	{
		printf("Files cannot open...");
		exit(-1);
	}

	printf("Delete Member\n");
	printf("=================\n");

	do
	{

		while (fscanf(fpdelete, "%[^\#]#%[^\#]#%[^\#]#%[^\#]#%[^\#]#%d#%[^\#]#%d#%[^\#]#%[^\n]\n", &member[i].name, &member[i].id, &member[i].ic, &member[i].gmail, &member[i].contactNo,
			&member[i].address.no, &member[i].address.jalan, &member[i].address.postcode, &member[i].address.city, &member[i].address.country) != EOF)
		{
			i++;
		}
		deleteCount = i;
		fclose(fpdelete);

		printf("\nEnter ID you want delete: ");
		rewind(stdin);
		scanf("%s", &deleteId);
		printf("==========================================================================================================================================================\n");
		printf("Member Name \tMemberID\tIC\t\t\tGmail\t\tContactNo\t\t\tAddress\n");
		printf("==========================================================================================================================================================\n");
		for (i = 0; i < deleteCount; i++)
		{
			if (strcmp(member[i].id, deleteId) == 0)
			{
				printf("%-15s %5s %20s %24s %16s %8d,%s,%d,%s,%s\n", member[i].name, member[i].id, member[i].ic, member[i].gmail, member[i].contactNo,
					member[i].address.no, member[i].address.jalan, member[i].address.postcode, member[i].address.city, member[i].address.country);
				printf("\n\n");
				count++;
			}
		}
		if (count == 0)
		{
			printf("No member id show !!! = %s", deleteId);
		}
		else
		{

			printf("Confirm to delete (Y=YES):");
			rewind(stdin);
			scanf("%c", &choice);

			if (toupper(choice) == 'Y')
			{
				fpDelete = fopen("memberData.txt", "w");
				if (!fpDelete)
				{
					printf("Files cannot open....");
					exit(-1);
				}
				for (i = 0; i < deleteCount; i++)
				{
					if (strcmp(member[i].id, deleteId) != 0)
					{
						fprintf(fpDelete, "%s#%s#%s#%s#%s#%d#%s#%d#%s#%s\n",
							member[i].name, member[i].id, member[i].ic, member[i].gmail, member[i].contactNo,
							member[i].address.no, member[i].address.jalan, member[i].address.postcode, member[i].address.city, member[i].address.country);
					}

				}
				fclose(fpDelete);
				printf("\n %d member delete recoreded\n\n", count);
			}
		}
		printf("\n\nAnother more deletion ? (Y=YES): ");
		rewind(stdin);
		scanf("%c", &ans);
	} while (toupper(ans) == 'Y');
}

double calculate(int qty, double price)
{
	double total;
	total = qty * price;
	return total;
}

char gradeOf(int score)
{
	char grade;

	if (score < 0 && score > 100)
	{
		grade = 'X';
	}
	else if (score >= 80)
	{
		grade = 'A';
	}
	else if (score >= 70)
	{
		grade = 'B';
	}
	else if (score >= 60)
	{
		grade = 'C';
	}
	else if (score >= 50)
	{
		grade = 'D';
	}
	else if (score >= 40)
	{
		grade = 'E';
	}
	else
	{
		grade = 'F';
	}

	return grade;

}

//Member - reporting function
void memberPurchaseHistory()
{
	FILE* fpItem;

	int i = 0, count = 0, j = 0, qty, score;
	double price, totalPrice;
	char add, confirm, addAno, grade;
	char id[90], itemID[80], itemName[70];
	Member member[90];

	fpItem = fopen("memberData.txt", "r");

	if (!fpItem)
	{
		printf("Files cannot open...");
		exit(-1);
	}
	printf("\n\n\n------------------------------Provide Us Your member ID!!!!-------------------------------\n");
	printf("\n(*Member is required to enter their Member ID before move to Member Purchasing History)\n");
	printf("==========================================================================================================================================================\n");
	printf("\nEnter member id: ");
	rewind(stdin);
	scanf("%s", &id);

	while (fscanf(fpItem, "%[^\#]#%[^\#]#%[^\#]#%[^\#]#%[^\#]#%d#%[^\#]#%d#%[^\#]#%[^\n]\n", &member[i].name, &member[i].id, &member[i].ic, &member[i].gmail, &member[i].contactNo,
		&member[i].address.no, &member[i].address.jalan, &member[i].address.postcode, &member[i].address.city, &member[i].address.country) != EOF)
	{
		i++;
	}
	fclose(fpItem);

	for (j = 0; j < i; j++)
	{
		if (strcmp(member[j].id, id) == 0)
		{
			printf("==========================================================================================================================================================\n");
			printf("Member Name \tMemberID\tIC\t\t\tGmail\t\tContactNo\t\t\tAddress\n");
			printf("==========================================================================================================================================================\n");
			printf("%-15s %5s %20s %24s %16s %8d,%s,%d,%s,%s\n", member[j].name, member[j].id, member[j].ic, member[j].gmail, member[j].contactNo,
				member[j].address.no, member[j].address.jalan, member[j].address.postcode, member[j].address.city, member[j].address.country);

		}
	}

	printf("\n---------------------------------------------------------------------------------------------------------------------------------------------\n");
	printf("Welcome to Member Purchase Record!!!!!\n");

	printf("\n\nMember Purchase Record\n");
	printf("=========================\n");

	printf("Decide to add on Item History ? (Y=YES): ");
	rewind(stdin);
	scanf("%c", &add);

	while (toupper(add) == 'Y')
	{

		//enter item id
		printf("\nItem id: ");
		rewind(stdin);
		scanf("%[^\n]", &itemID);

		//enter item name
		printf("Item name: ");
		rewind(stdin);
		scanf("%[^\n]", &itemName);

		//enter quantity
		printf("Quantity: ");
		rewind(stdin);
		scanf("%d", &qty);

		//enter price
		printf("Price: ");
		rewind(stdin);
		scanf("%lf", &price);

		//enter comfortable score for the item
		printf("How much is the comfortable score of the Item (0-100): ");
		rewind(stdin);
		scanf("%d", &score);

		//confirmation
		printf("\n\nAre you sure want to add this item history ? (Y=YES): ");
		rewind(stdin);
		scanf("%c", &confirm);


		totalPrice = calculate(qty, price);

		grade = gradeOf(score);

		if (toupper(confirm) == 'Y')
		{
			printf("==========================================================================================================================================================\n");
			printf("ItemID\t\tItemName\tQuantity\tPrice\t\tTotalPrice\tComfortable Score\tGrade Record\n");
			printf("==========================================================================================================================================================\n");
			printf("%-5s %19s %10d %15.2f %19.2f %16d %20c", itemID, itemName, qty, price, totalPrice, score, grade);
			count++;
		}
		printf("\n\n\nWant to continue add on ? (Y=YES N=NO): ");
		rewind(stdin);
		scanf("%c", &add);


	}

	printf("\n%d item is recorded.\n", count);

}



//Sales Main   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void salesMain() {
	int choice = 0;

	do {
		printf("\t\t\t\t\t\t\t     WELCOME TO SALES SYSTEM\n");
		printf("=================================================================================================================================================\n");
		printf("Please key in (1-7) only:\n");
		printf("1. Display all sales orders\n");
		printf("2. Add sales order\n");
		printf("3. Edit a sales order\n");
		printf("4. Delete a sales order\n");
		printf("5. Search for a sales order\n");
		printf("6. Generate sales report\n");
		printf("7. Exit\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
		rewind(stdin);
		system("cls");

		switch (choice) {
		case 1:
			displaySalesOrders();
			break;

		case 2:
			addSalesOrder();
			break;

		case 3:
			editSalesOrder();
			break;

		case 4:
			deleteSalesOrder();
			break;

		case 5:
			searchSalesOrder();
			break;

		case 6:
			salesReport();
			break;

		case 7:
			printf("Exiting program...\n");
			break;

		default:
			printf("Invalid choice. Please try again.\n");
			break;
		}
	} while (choice != 7);

}
// UNCOMMENT yyq
/*

//Sales - display function
void displaySalesOrders() {
	Sales sales;
	FILE* displaytxt;
	int count = 0;

	displaytxt = fopen("sales.txt", "r");
	if (displaytxt == NULL) {
		printf("File open error...");
		exit(-1);
	}

	printf("\t\t\t\t\t\t\t        SALES ORDER LIST :)\n");
	printf("=================================================================================================================================================\n");
	printf("Sales ID    Sales Name\t\tSales Description\t\t\t Sales Amount\tPayment Method\t   Shipping Info     Sales Payment\n");
	printf("========    ==========          =================                        ============   ==============     =============     =============\n");

	while (fscanf(displaytxt, "%d|%[^|]|%[^|]|%d|%[^|]|%[^|]|%lf|%d|%[^|]|%lf|%d|%d\n", &sales.salesId, &sales.salesName, &sales.salesDescription, &sales.salesAmount, &sales.paymentMethod, &sales.shippingInfo, &sales.salesPayment, &sales.item.itemId, &sales.item.itemName, &sales.item.itemPrice, &sales.item.itemQuantity, &sales.item.numItems) != EOF) {
		printf("%-11d %-19s %-40s %-14d %-18s %-17s %-8.2f\n", sales.salesId, sales.salesName, sales.salesDescription, sales.salesAmount, sales.paymentMethod, sales.shippingInfo, sales.salesPayment);
		count++;
	}

	fclose(displaytxt);

	if (count == 0) {
		printf("No sales orders found.\n");
	}

}


//Sales - add function
void addSalesOrder() {
	Sales sales;
	FILE* addtxt;
	int count = 0;
	int i, j, n;
	addtxt = fopen("sales.txt", "a");
	if (addtxt == NULL) {
		printf("File open error...");
		exit(-1);
	}

	printf("\t\t\t\t\t\t\t        ADD NEW SALES ORDER\n");
	printf("=================================================================================================================================================\n");

	printf("Sales ID (1-1000): ");
	scanf("%d", &sales.salesId);
	rewind(stdin);

	printf("Sales Name (Alphabet only): ");
	scanf("%[^\n]", sales.salesName);
	rewind(stdin);

	printf("Sales Description (Alphabet only): ");
	scanf("%[^\n]", sales.salesDescription);
	rewind(stdin);

	printf("Sales Amount (Number only): ");
	scanf("%d", &sales.salesAmount);
	rewind(stdin);

	printf("Payment Method (Online Banking/Cash): ");
	scanf("%[^\n]", sales.paymentMethod);
	rewind(stdin);

	printf("Shipping Info (Exp:S001): ");
	scanf("%[^\n]", sales.shippingInfo);
	rewind(stdin);

	printf("Sales Payment (Exp:10.00): ");
	scanf("%lf", &sales.salesPayment);
	rewind(stdin);

	printf("Enter the number of items (Number only): ");
	scanf("%d", &n);
	scanf("%d", &n);
	rewind(stdin);

	for (i = 0; i < n; i++) {
		printf("\nItem %d\n", i + 1);
		printf("Item ID (Number only): ");
		scanf("%d", &sales.item.itemId);
		rewind(stdin);

		printf("Item Name (Exp:Tupperware Mini): ");
		scanf("%[^\n]", sales.item.itemName);
		rewind(stdin);

		printf("Item Price (Number only): ");
		scanf("%lf", &sales.item.itemPrice);
		rewind(stdin);

		printf("Item Quantity (Number only): ");
		scanf("%d", &sales.item.itemQuantity);
		rewind(stdin);

		sales.item.numItems = n;

		fprintf(addtxt, "%d|%s|%s|%d|%s|%s|%.2lf|%d|%s|%.2lf|%d|%d\n", sales.salesId, sales.salesName, sales.salesDescription, sales.salesAmount, sales.paymentMethod, sales.shippingInfo, sales.salesPayment,
			sales.item.itemId, sales.item.itemName, sales.item.itemPrice, sales.item.itemQuantity, sales.item.numItems);
	}

	fclose(addtxt);
	printf("\nSales order added successfully.\n");
}




//Sales - edit function
void editSalesOrder() {
	Sales sales[NUM_OF_SALES] = { 0 };
	FILE* edittxt, * editText;
	int salesId, found = 0;
	int count = 0;
	int i, j, n;
	char choice;

	edittxt = fopen("sales.txt", "r");

	if (edittxt == NULL) {
		printf("File open error...");
		exit(-1);
	}

	printf("\n\t\t\t\t\t\t\tEDIT SALES ORDER\n");
	printf("Enter the Sales ID to edit (Exp:1) : ");
	scanf("%d", &salesId);


	printf("=================================================================================================================================================\n");
	printf("Sales ID    Sales Name\t\tSales Description\t\t\t Sales Amount\tPayment Method\t  Shipping Info   \tSales Payment\n");
	printf("========    ==========          =================                        ============   ==============     =============     =============       ");
	i = 0;
	while (fscanf(edittxt, "%d|%[^|]|%[^|]|%d|%[^|]|%[^|]|%lf|%d|%[^|]|%lf|%d|%d\n", &sales[i].salesId, &sales[i].salesName, &sales[i].salesDescription, &sales[i].salesAmount, &sales[i].paymentMethod, &sales[i].shippingInfo, &sales[i].salesPayment, &sales[i].item.itemId, &sales[i].item.itemName, &sales[i].item.itemPrice, &sales[i].item.itemQuantity, &sales[i].item.numItems) != EOF) {
		count++;
		if (sales[i].salesId == salesId) {
			found = 1;
			printf("%-11d %-19s %-40s %-14d %-18s %-17s %-8.2f\n", sales[i].salesId, sales[i].salesName, sales[i].salesDescription, sales[i].salesAmount, sales[i].paymentMethod, sales[i].shippingInfo, sales[i].salesPayment);
			printf("\nDo you want to edit this sales order? (Y/N): ");
			rewind(stdin);
			scanf("%c", &choice);

			if (toupper(choice) == 'Y') {
				printf("\n1. Sales Name");
				printf("\n2. Sales Description");
				printf("\n3. Sales Amount");
				printf("\n4. Payment Method");
				printf("\n5. Shipping Info");
				printf("\n6. Sales Payment");
				printf("\nEnter your choice: ");
				scanf("%d", &n);

				switch (n) {
				case 1:
					printf("Enter new Sales Name: ");
					rewind(stdin);
					gets(sales[i].salesName);
					break;

				case 2:
					printf("Enter new Sales Description: ");
					rewind(stdin);
					gets(sales[i].salesDescription);
					break;

				case 3:
					printf("Enter new Sales Amount: ");
					rewind(stdin);
					scanf("%d", &sales[i].salesAmount);
					break;

				case 4:
					printf("Enter new Payment Method: ");
					rewind(stdin);
					gets(sales[i].paymentMethod);
					break;

				case 5:
					printf("Enter new Shipping Info: ");
					rewind(stdin);
					gets(sales[i].shippingInfo);
					break;

				case 6:
					printf("Enter new Sales Payment: ");
					rewind(stdin);
					scanf("%f", &sales[i].salesPayment);
					break;


				default:
					printf("Invalid choice. Please try again.\n");

				}
				printf("\nChanges saved successfully!\n");
			}
		}
		i++;
	}
	fclose(edittxt);

	editText = fopen("sales.txt", "w");

	if (editText == NULL) {
		printf("File open error...");
		exit(-1);
	}
	for (j = 0; j < i; j++) {
		fprintf(editText, "%d|%s|%s|%d|%s|%s|%.2f|%d|%s|%.2f|%d|%d\n", sales[j].salesId, sales[j].salesName, sales[j].salesDescription, sales[j].salesAmount, sales[j].paymentMethod, sales[j].shippingInfo, sales[j].salesPayment,
			sales[j].item.itemId, sales[j].item.itemName, sales[j].item.itemPrice, sales[j].item.itemQuantity, sales[j].item.numItems);
	}

	if (!editText) {
		printf("Sales order not found.\n");
	}

	fclose(editText);

	system("cls");
}

//Sales - delete function
void deleteSalesOrder() {
	Sales sales[NUM_OF_SALES];
	FILE* deletetxt;
	FILE* deleted;
	int salesId, found = 0;
	int count = 0;
	char choice;

	deletetxt = fopen("sales.txt", "r");

	if (deletetxt == NULL) {
		printf("File open error...");
		exit(-1);
	}

	printf("Enter the Sales ID to delete: ");
	scanf("%d", &salesId);
	rewind(stdin);

	while (fscanf(deletetxt, "%d|%[^|]|%[^|]|%d|%[^|]|%[^|]|%lf|%d|%[^|]|%lf|%d|%d\n", &sales[count].salesId, &sales[count].salesName, &sales[count].salesDescription, &sales[count].salesAmount, &sales[count].paymentMethod, &sales[count].shippingInfo, &sales[count].salesPayment, &sales[count].item.itemId, &sales[count].item.itemName, &sales[count].item.itemPrice, &sales[count].item.itemQuantity, &sales[count].item.numItems) != EOF) {
		count++;
	}
	fclose(deletetxt);

	deleted = fopen("sales.txt", "w");
	for (int i = 0; i < count; i++) {
		if (sales[i].salesId != salesId) {
			fprintf(deleted, "%d|%s|%s|%d|%s|%s|%.2f|%d|%s|%.2f|%d|%d\n", sales[i].salesId, sales[i].salesName, sales[i].salesDescription, sales[i].salesAmount, sales[i].paymentMethod, sales[i].shippingInfo, sales[i].salesPayment,
				sales[i].item.itemId, sales[i].item.itemName, sales[i].item.itemPrice, sales[i].item.itemQuantity, sales[i].item.numItems);
			found = 1;
		}
	}

	if (!found) {
		printf("Sales ID not found.\n");
	}
	else {
		printf("Sales ID %d deleted.\n", salesId);
	}
	fclose(deleted);
}

//Sales - search function
void searchSalesOrder() {
	Sales sales[NUM_OF_SALES];
	FILE* searchtxt;
	int salesId, found = 0;
	int count = 0;

	searchtxt = fopen("sales.txt", "r");

	if (searchtxt == NULL) {
		printf("File open error...");
		exit(-1);
	}

	printf("Enter the Sales ID to search: ");
	scanf("%d", &salesId);
	rewind(stdin);

	while (fscanf(searchtxt, "%d|%[^|]|%[^|]|%d|%[^|]|%[^|]|%lf|%d|%[^|]|%lf|%d|%d\n", &sales[count].salesId, &sales[count].salesName, &sales[count].salesDescription, &sales[count].salesAmount, &sales[count].paymentMethod, &sales[count].shippingInfo, &sales[count].salesPayment, &sales[count].item.itemId, &sales[count].item.itemName, &sales[count].item.itemPrice, &sales[count].item.itemQuantity, &sales[count].item.numItems) != EOF) {
		if (sales[count].salesId == salesId) {
			printf("Sales ID %d found.\n", salesId);
			printf("Sales Name: %s\n", sales[count].salesName);
			printf("Sales Description: %s\n", sales[count].salesDescription);
			printf("Sales Amount: %d\n", sales[count].salesAmount);
			printf("Payment Method: %s\n", sales[count].paymentMethod);
			printf("Shipping Info: %s\n", sales[count].shippingInfo);
			printf("Sales Payment: %.2lf\n", sales[count].salesPayment);
			found = 1;
			break;
		}
		count++;
	}

	if (!found) {
		printf("Sales ID not found.\n");
	}

	fclose(searchtxt);
}

//Sales - report function
void salesReport() {
	Sales sales[NUM_OF_SALES];
	FILE* reporttxt;
	int count = 0;
	double totalPayment = 0.0;
	reporttxt = fopen("sales.txt", "r");

	if (reporttxt == NULL) {
		printf("File open error...");
		exit(-1);
	}

	printf("\t\t\t\t\t\t\t\tSALES REPORT\n");
	printf("=================================================================================================================================================\n");
	printf("Sales ID    Sales Name\t\tSales Description\t\t\t Sales Amount\tPayment Method\t   Shipping Info\tSales Payment\n");
	printf("========    ==========          =================                        ============   ==============     =============     =============       \n");

	while (fscanf(reporttxt, "%d|%[^|]|%[^|]|%d|%[^|]|%[^|]|%lf|%d|%[^|]|%lf|%d|%d\n", &sales[count].salesId, &sales[count].salesName, &sales[count].salesDescription, &sales[count].salesAmount, &sales[count].paymentMethod, &sales[count].shippingInfo, &sales[count].salesPayment, &sales[count].item.itemId, &sales[count].item.itemName, &sales[count].item.itemPrice, &sales[count].item.itemQuantity, &sales[count].item.numItems) != EOF) {
		printf("%-11d %-19s %-40s %-14d %-18s %-17s %-8.2f\n", sales[count].salesId, sales[count].salesName, sales[count].salesDescription, sales[count].salesAmount, sales[count].paymentMethod, sales[count].shippingInfo, sales[count].salesPayment);
		totalPayment += sales[count].salesPayment;
		count++;
	}

	printf("\nTotal Sales Payment: $%.2lf\n", totalPayment);

	fclose(reporttxt);
}

*/


// NEW yyq
void addSalesOrder() {
	Sales s;
	memset(&s, 0, sizeof(s));
	rewind(stdin);
	boundary_collect_sale(&s);                   /* gather input via boundary */
	if (sales_add_order(&s) == 0)                /* append via sales_repo.c */
		printf("\nSales order added successfully.\n");
	else
		printf("\nError: could not add sales order.\n");
}

// NEW yyq
void displaySalesOrders() {
	Sales arr[NUM_OF_SALES];
	int n = sales_load_all(arr, NUM_OF_SALES);  /* reads sales.txt via sales_repo.c */
	boundary_print_sales(arr, n);               /* prints via sales_boundary.c */
}

// NEW yyq
void editSalesOrder() {
	int salesId;
	printf("Enter the Sales ID to edit (Exp:1) : ");
	scanf("%d", &salesId);
	rewind(stdin);

	Sales arr[NUM_OF_SALES];
	int n = sales_load_all(arr, NUM_OF_SALES);
	if (n == 0) {
		printf("No sales orders found.\n");
		return;
	}

	int idx = -1;
	for (int i = 0; i < n; ++i) {
		if (arr[i].salesId == salesId) { idx = i; break; }
	}
	if (idx == -1) {
		printf("Sales ID not found.\n");
		return;
	}

	printf("Editing Sales ID %d. Enter new details (will overwrite existing record):\n", salesId);
	Sales updated;
	memset(&updated, 0, sizeof(updated));
	updated.salesId = salesId;   /* keep same id or allow user to change */
	rewind(stdin);
	boundary_collect_sale(&updated);

	if (sales_update_order_by_index(idx, &updated) == 0) {
		printf("Changes saved successfully!\n");
	}
	else {
		printf("Error saving changes.\n");
	}
}

// NEW yyq
void deleteSalesOrder() {
	int salesId;
	printf("Enter the Sales ID to delete: ");
	scanf("%d", &salesId);
	rewind(stdin);

	if (sales_delete_by_id(salesId) == 0) {
		printf("Sales ID %d deleted.\n", salesId);
	}
	else {
		printf("Sales ID not found or error.\n");
	}
}

// NEW yyq
void searchSalesOrder() {
	int salesId;
	printf("Enter the Sales ID to search: ");
	scanf("%d", &salesId);
	rewind(stdin);

	Sales arr[NUM_OF_SALES];
	int n = sales_load_all(arr, NUM_OF_SALES);
	int found = 0;
	for (int i = 0; i < n; ++i) {
		if (arr[i].salesId == salesId) {
			printf("Sales ID %d found.\n", salesId);
			printf("Sales Name: %s\n", arr[i].salesName);
			printf("Sales Description: %s\n", arr[i].salesDescription);
			printf("Sales Amount: %d\n", arr[i].salesAmount);
			printf("Payment Method: %s\n", arr[i].paymentMethod);
			printf("Shipping Info: %s\n", arr[i].shippingInfo);
			printf("Sales Payment: %.2lf\n", arr[i].salesPayment);
			found = 1;
			break;
		}
	}
	if (!found) printf("Sales ID not found.\n");
}

// NEW yyq
void salesReport() {
	Sales arr[NUM_OF_SALES];
	int n = sales_load_all(arr, NUM_OF_SALES);
	if (n == 0) {
		printf("No sales orders found.\n");
		return;
	}

	boundary_print_sales(arr, n);  /* prints rows */
	double total = sales_total_payment(arr, n);
	printf("\nTotal Sales Payment: $%.2lf\n", total);
}


//Stock Main  //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void stockMain() {
	FILE* fp;
	fp = fopen("stock.dat", "rb");
	if (fp == NULL) {
		fp = fopen("stock.dat", "wb");
		if (fp == NULL) {
			printf("Error opening file.\n");
			exit(1);
		}
	}
	int choice;
	do {
		printf("\nEnter your choice:\n");
		printf("1. Add Stock Item\n");
		printf("2. Search Stock Item\n");
		printf("3. Modify Stock Item\n");
		printf("4. Display All Stock Items\n");
		printf("5. Delete Stock Item\n");
		printf("6. Report Stock\n");
		printf("7. Exit\n");
		scanf("%d", &choice);
		switch (choice) {
		case 1:
			addStock("stock.dat");
			break;
		case 2:
			searchStock(fp);
			break;
		case 3:
			modifyStock(fp);
			break;
		case 4:
			displayStock("stock.dat");
			break;
		case 5:
			deleteStock(fp);
			break;
		case 6:
			reportStock(fp);
			break;
		case 7:
			break;
		default:
			printf("Invalid choice. Try again.\n");
		}
	} while (choice != 7);
	fclose(fp);
}

//Stock - add function
void addStock(const char* filename) {
	FILE* fp;
	fp = fopen(filename, "ab");
	if (fp == NULL) {
		printf("Error: Could not open file.\n");
		return;
	}
	StockItem item;
	printf("Enter stock item details:\n");
	printf("ID: ");
	rewind(stdin);
	scanf("%d", &item.id);
	printf("Name: ");
	rewind(stdin);
	scanf("%s", item.name);
	printf("Quantity: ");
	rewind(stdin);
	scanf("%d", &item.quantity);
	printf("Price: ");
	rewind(stdin);
	scanf("%lf", &item.price);
	printf("Enter the sell price of the item: ");
	rewind(stdin);
	scanf("%lf", &item.sellPrice);

	fwrite(&item, sizeof(StockItem), 1, fp);
	printf("Stock item added successfully.\n");
	fclose(fp);
}

//Stock - search function
void searchStock() {
	int id;
	printf("Enter ID of stock item to search: ");
	scanf("%d", &id);
	FILE* fp;
	fp = fopen("stock.dat", "rb");
	if (fp == NULL) {
		printf("Error: Could not open file.\n");
		return;
	}
	StockItem item;
	while (fread(&item, sizeof(item), 1, fp) == 1) {
		if (item.id == id) {
			printf("ID: %d\n", item.id);
			printf("Name: %s\n", item.name);
			printf("Quantity: %d\n", item.quantity);
			printf("Price: %.2lf\n", item.price);
			printf("sellPrice: %.2lf\n", item.sellPrice);
			fclose(fp);
			return;
		}
	}
	fclose(fp);
	printf("Stock item not found.\n");
}


//Stock - modify function
void modifyStock() {
	int id, i = 0, record = 0;
	printf("Enter ID of the item to modify: ");
	rewind(stdin);
	scanf("%d", &id);

	FILE* fp, * fp2;
	fp = fopen("stock.dat", "rb");
	if (fp == NULL) {
		printf("Error: Could not open file.\n");
		return;
	}

	StockItem item[20];
	int found = 0;

	while (fread(&item[i], sizeof(StockItem), 1, fp)) {
		i++;
	}
	record = i;
	fclose(fp);

	for (i = 0; i < record; i++) {
		if (item[i].id == id) {
			printf("ID: %d\n", item[i].id);
			printf("Name: %s\n", item[i].name);
			printf("Quantity: %d\n", item[i].quantity);
			printf("Price: %.2f\n", item[i].price);
			printf("sellPrice: %.2f\n", item[i].sellPrice);
			printf("\nEnter updated ID: ");
			rewind(stdin);
			scanf("%d", &item[i].id);

			printf("Enter updated name: ");
			rewind(stdin);
			scanf("%s", item[i].name);

			printf("Enter updated quantity: ");
			rewind(stdin);
			scanf("%d", &item[i].quantity);

			printf("Enter updated price: ");
			rewind(stdin);
			scanf("%lf", &item[i].price);

			printf("Enter updated selling price: ");
			rewind(stdin);
			scanf("%lf", &item[i].sellPrice);
			printf("Stock item updated succesfully.\n");

			found = 1;
			break;
		}
	}
	fp2 = fopen("stock.dat", "wb");
	for (i = 0; i < record; i++) {
		fwrite(&item[i], sizeof(StockItem), 1, fp2);
	}
	fclose(fp2);
	if (!found) {
		printf("Error: Could not find item with ID %d.\n", id);
	}
}

//Stock - display function
void displayStock(const char* filename) {
	FILE* fp;
	fp = fopen(filename, "rb");
	if (fp == NULL) {
		printf("Error: Could not open file.\n");
		return;
	}
	printf("==================================================================================\n");
	printf("%-10s %-20s %-10s %-10s %-10s\n", "ID", "Name", "Quantity", "Price", "sellPrice");
	printf("==================================================================================\n");
	StockItem item;
	while (fread(&item, sizeof(StockItem), 1, fp) == 1) {
		printf("%-10d %-20s %-10d %-10.2f %-10.2f\n", item.id, item.name, item.quantity, item.price, item.sellPrice);
	}
	fclose(fp);
}


//Stock - delete function
void deleteStock() {
	int idToDelete;
	printf("Enter ID of stock item to delete: ");
	scanf("%d", &idToDelete);
	FILE* fp;
	fp = fopen("stock.dat", "rb");
	if (fp == NULL) {
		printf("Error: Could not open file.\n");
		return;
	}

	FILE* tempFile = fopen("temp.dat", "wb");
	if (tempFile == NULL) {
		printf("Error: Could not open temporary file.\n");
		return;
	}

	int numDeleted = 0;
	StockItem item;
	while (fread(&item, sizeof(item), 1, fp) == 1) {
		if (item.id == idToDelete) {
			numDeleted++;
		}
		else {
			fwrite(&item, sizeof(item), 1, tempFile);
		}
	}

	fclose(fp);
	fclose(tempFile);

	if (numDeleted == 0) {
		printf("Error: Stock item not found.\n");
	}
	else {
		fp = fopen("stock.dat", "wb");
		tempFile = fopen("temp.dat", "rb");
		while (fread(&item, sizeof(item), 1, tempFile) == 1) {
			fwrite(&item, sizeof(item), 1, fp);
		}
		fclose(fp);
		fclose(tempFile);
		printf("%d item(s) deleted successfully.\n", numDeleted);
	}
}

//Stock - report function
void reportStock() {
	FILE* fp;
	fp = fopen("stock.dat", "rb");
	if (fp == NULL) {
		printf("Error: Could not open file.\n");
		return;
	}
	int total_quantity = 0;
	double total_cost = 0.0;
	double total_revenue = 0.0;
	double total_profit = 0.0;
	StockItem item;
	printf("==================================================================================\n");
	printf("%-10s %-20s %-10s %-10s %-10s %-10s\n", "ID", "Name", "Quantity", "Cost", "Revenue", "Profit");
	printf("==================================================================================\n");
	while (fread(&item, sizeof(item), 1, fp) == 1) {
		double cost = item.quantity * item.price;
		double revenue = item.quantity * item.sellPrice;
		double profit = revenue - cost;
		printf("%-10d %-20s %-10d %-10.2lf %-10.2lf %-10.2lf\n", item.id, item.name, item.quantity, cost, revenue, profit);
		total_quantity += item.quantity;
		total_cost += cost;
		total_revenue += revenue;
		total_profit += profit;
	}
	printf("\nTotal Quantity: %d\n", total_quantity);
	printf("Total Cost: %.2lf\n", total_cost);
	printf("Total Revenue: %.2lf\n", total_revenue);
	printf("Total Profit: %.2lf\n", total_profit);
	fclose(fp);
}

