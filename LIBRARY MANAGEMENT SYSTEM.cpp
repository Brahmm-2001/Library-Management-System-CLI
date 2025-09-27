

//****************************************************************************\\
//             L I B R A R Y  M A N A G E M E N T   S Y S T E M               \\
//****************************************************************************\\


//***************************************************************
//                   HEADER FILES USED IN THIS PROJECT
//***************************************************************

#include <fstream.h>
#include <conio.h>
#include <stdio.h>
#include <process.h>
#include <string.h>
#include <iomanip.h>

//***************************************************************
//			PROTOTYPE OF THE FUNCTIONS USED IN THE PROGRAM
//***************************************************************

void write_book();
void write_student();
void delete_book();
void delete_student();
void modify_book();
void modify_student();
void display_allb();
void display_alls();
void display_spb(char n[]);
void display_sps(char n[]);
void book_issue();
void book_deposit();
void intro();
void admin_menu();
void security();

//***************************************************************
//                  CLASSES USED IN THIS PROJECT
//***************************************************************

class book
{
	char bno[6];
	char price[5];
	char bname[50];
	char aname[20];

public:
	void add_book()
	{
		cout << "\n\nADD A NEW BOOK.......\n";
		cout << "\n\nEnter the following details of the Book :- ";
		cout << "\n\n\tBook no. : ";
		cin >> bno;
		cout << "\n\n\tName of The Book : ";
		gets(bname);
		cout << "\n\n\tAuthor of the Book : ";
		gets(aname);
		cout << "\n\n\tPrice of the Book : Rs ";
		cin >> price;
		cout << "\n\n\nBook is successfully Added to the Library.....";
	}
	void show_book()
	{
		cout << "\nBook no. : ";
		cout << bno;
		cout << "\n\nBook Name : ";
		puts(bname);
		cout << "\nAuthor's Name : ";
		puts(aname);
		cout << "\nPrice : Rs ";
		cout << price;
	}
	void modify_book()
	{
		cout << "\nBook no. : " << bno;
		cout << "\nModify Book Name : ";
		gets(bname);
		cout << "\nModify Author's Name : ";
		gets(aname);
		cout << "\nModify Price : Rs ";
		cin >> price;
	}
	char *retbno()
	{
		return bno;
	}
	void report()
	{
		cout << setw(7) << bno << setw(25) << bname << setw(25) << aname << setw(20) << price << endl;
	}
}; // End of class Book

//******************************************************************************

class student
{
	char rno[5];
	char std[5];
	char admno[6];
	char name[20];
	char stbno[6];
	int token;

public:
	void create_student()
	{
		clrscr();
		cout << "\nNEW STUDENT ENTRY......\n";
		cout << "\n\nEnter the following details of the Student :- ";
		cout << "\n\n\tAdmission no. : ";
		cin >> admno;
		cout << "\n\n\tName of the Student : ";
		gets(name);
		cout << "\n\n\tClass of the Student : ";
		gets(std);
		cout << "\n\n\tRoll. no. of the Student : ";
		cin >> rno;
		token = 0;
		stbno[0] = '/0';
		cout << "\n\n\nNew Student is added successfully......";
	}
	void show_student()
	{
		cout << "\nAdmission no. : ";
		cout << admno;
		cout << "\n\nStudent's Name : ";
		puts(name);
		cout << "\nStudent's Class : ";
		puts(std);
		cout << "\nStudent's Roll. no. : ";
		cout << rno;
		cout << "\n\nNo of Book issued : " << token;
		if (token == 1)
		{
			cout << "\n\nBook no. : ";
			cout << stbno;
		}
	}
	void modify_student()
	{
		cout << "\nAdmission no. : " << admno;
		cout << "\n\nModify Student's Name : ";
		gets(name);
		cout << "\nModify Student's Class : ";
		gets(std);
		cout << "\nModify Student's Roll. no. : ";
		cin >> rno;
	}
	char *retadmno()
	{
		return admno;
	}
	char *retstbno()
	{
		return stbno;
	}
	int rettoken()
	{
		return token;
	}
	void addtoken()
	{
		token = 1;
	}
	void resettoken()
	{
		token = 0;
	}
	void getstbno(char t[])
	{
		strcpy(stbno, t);
	}
	void report()
	{
		cout << setw(7) << admno << setw(20) << name << setw(15) << std << setw(19) << rno << setw(20) << token << endl;
	}
}; // End of class Student

//***************************************************************
//      GLOBALLY DECLARED STREAM OBJECTS AND OBJECT
//***************************************************************

//-----------------
fstream fp, fp1;
//-----------------
book bk;
//-----------------
student st;
//-----------------

//******************************************************************************
//      FUNCTION TO WRITE STUDENT AND BOOK RECORD IN THEIR RESPECTIVE FILE
//******************************************************************************

void write_book()
{
	char ch;
	fp.open("book.dat", ios::out | ios::app);
	do
	{
		clrscr();
		bk.add_book();
		fp.write((char *)&bk, sizeof(book));
		cout << "\n\n\nDo you want to add more record (y/n?) : ";
		cin >> ch;
	} while (ch == 'y' || ch == 'Y');
	fp.close();
}

//******************************************************************************

void write_student()
{
	char ch;
	fp.open("student.dat", ios::out | ios::app);
	do
	{
		st.create_student();
		fp.write((char *)&st, sizeof(student));
		cout << "\n\n\ndo you want to add more record : (y/n?)";
		cin >> ch;
	} while (ch == 'y' || ch == 'Y');
	fp.close();
}

//******************************************************************************
//     FUNCTION TO DISPLAY SPECIFIC RECORD FROM THE STUDENT AND BOOK FILES
//******************************************************************************

void display_spb(char n[])
{
	cout << "\n\nBOOK DETAILS :- \n";
	int flag = 0;
	fp.open("book.dat", ios::in);
	while (fp.read((char *)&bk, sizeof(book)))
	{
		if (strcmpi(bk.retbno(), n) == 0)
		{
			bk.show_book();
			flag = 1;
		}
	}
	fp.close();
	if (flag == 0)
		cout << "\n\nBook does not exist !!!!";
	cout << "\n\n\n\n\n\n\t<Press any key to continue>";
	getch();
}

//******************************************************************************

void display_sps(char n[])
{
	cout << "\n\nSTUDENT DETAILS\n";
	int flag = 0;
	fp.open("student.dat", ios::in);
	while (fp.read((char *)&st, sizeof(student)))
	{
		if ((strcmpi(st.retadmno(), n) == 0))
		{
			st.show_student();
			flag = 1;
		}
	}
	fp.close();
	if (flag == 0)
		cout << "\n\nStudent record does not exist !!!!!";
	cout << "\n\n\n\n\n\n\t<Press any key to continue>";
	getch();
}

//******************************************************************************
//      FUNCTION TO MODIFY STUDENT AND BOOK RECORD IN THEIR RESPECTIVE FILE
//******************************************************************************

void modify_book()
{
	char n[6];
	int found = 0;
	clrscr();
	cout << "\n\n\tMODIFY BOOK RECORD.........";
	cout << "\n\n\n\tEnter the Book no. : ";
	cin >> n;
	fp.open("book.dat", ios::in | ios::out);
	while (fp.read((char *)&bk, sizeof(book)) && found == 0)
	{
		if (strcmpi(bk.retbno(), n) == 0)
		{
			bk.show_book();
			cout << "\n\n\n\nEnter the New Details for the Book :- " << endl;
			bk.modify_book();
			int pos = -1 * sizeof(bk);
			fp.seekp(pos, ios::cur);
			fp.write((char *)&bk, sizeof(book));
			cout << "\n\n\t Record Updated";
			found = 1;
		}
	}
	fp.close();
	if (found == 0)
		cout << "\n\n Book does not exist !!!!";
	cout << "\n\n\n\n\n\n\t<Press any key to continue>";
	getch();
}

//******************************************************************************

void modify_student()
{
	char n[6];
	int found = 0;
	clrscr();
	cout << "\n\n\tMODIFY STUDENT RECORD... ";
	cout << "\n\n\tEnter the Admission no. of The student : ";
	cin >> n;
	fp.open("student.dat", ios::in | ios::out);
	while (fp.read((char *)&st, sizeof(student)) && found == 0)
	{
		if (strcmpi(st.retadmno(), n) == 0)
		{
			st.show_student();
			cout << "\n\n\n\nEnter the New Details for the Student : " << endl;
			st.modify_student();
			int pos = -1 * sizeof(st);
			fp.seekp(pos, ios::cur);
			fp.write((char *)&st, sizeof(student));
			cout << "\n\n\t Record Updated";
			found = 1;
		}
	}
	fp.close();
	if (found == 0)
		cout << "\n\n Record does not exist !!!!!";
	cout << "\n\n\n\n\n\n\t<Press any key to continue>";
	getch();
}

//******************************************************************************
//   FUNCTIONS TO DELETE STUDENT AND BOOK RECORDS FROM THEIR RESPECTIVE FILE
//******************************************************************************

void delete_student()
{
	char n[6];
	int flag = 0;
	clrscr();
	cout << "\n\n\n\tDELETE STUDENT...";
	cout << "\n\nEnter the Admission no. of the Student You want to delete : ";
	cin >> n;
	fp.open("student.dat", ios::in | ios::out);
	fstream fp2;
	fp2.open("Temp.dat", ios::out);
	fp.seekg(0, ios::beg);
	while (fp.read((char *)&st, sizeof(student)))
	{
		if (strcmpi(st.retadmno(), n) != 0)
			fp2.write((char *)&st, sizeof(student));
		else
			flag = 1;
	}
	fp2.close();
	fp.close();
	remove("student.dat");
	rename("Temp.dat", "student.dat");
	if (flag == 1)
		cout << "\n\n\tRecord Deleted....";
	else
		cout << "\n\nRecord does not exist !!!!!!";
	cout << "\n\n\n\n\n\n\t<Press any key to continue>";
	getch();
}

//******************************************************************************

void delete_book()
{
	char n[6];
	int flag = 0;
	clrscr();
	cout << "\n\n\n\tDELETE BOOK ...";
	cout << "\n\nEnter the Book no. of the Book You want Tto delete : ";
	cin >> n;
	fp.open("book.dat", ios::in | ios::out);
	fstream fp2;
	fp2.open("Temp.dat", ios::out);
	fp.seekg(0, ios::beg);
	while (fp.read((char *)&bk, sizeof(book)))
	{
		if (strcmpi(bk.retbno(), n) != 0)
			fp2.write((char *)&bk, sizeof(book));
		else
			flag = 1;
	}
	fp2.close();
	fp.close();
	remove("book.dat");
	rename("Temp.dat", "book.dat");
	if (flag == 1)
		cout << "\n\n\tRecord Deleted......";
	else
		cout << "\n\nRecord not exist !!!!!";
	cout << "\n\n\n\n\n\n\t<Press any key to continue>";
	getch();
}

//*******************************************************************
//    	FUNCTION TO DISPLAY LIST OF ALL THE STUDENTS AND BOOKS
//*******************************************************************

void display_alls()
{
	clrscr();
	fp.open("student.dat", ios::in);
	if (!fp)
	{
		cout << "ERROR!!! FILE COULD NOT BE OPEN ";
		getch();
		return;
	}

	cout << "\n\n\t\tLIST OF THE STUDENTS\n\n";
	cout << " =================================================================================================\n";
	cout << " Admission No." << setw(13) << "Name" << setw(15) << "Class" << setw(20) << "Roll.no." << setw(25) << "Book Issued\n";
	cout << " =================================================================================================\n";

	while (fp.read((char *)&st, sizeof(student)))
	{
		st.report();
	}
	fp.close();
	cout << "\n\n\n\n\n\n\t<Press any key to continue>";
	getch();
}

//******************************************************************************

void display_allb()
{
	clrscr();
	fp.open("book.dat", ios::in);
	if (!fp)
	{
		cout << "ERROR!!! FILE COULD NOT BE OPEN ";
		getch();
		return;
	}

	cout << "\n\n\t\tLIST OF THE AVAILABLE BOOKS\n\n";
	cout << " ===================================================================================\n";
	cout << " Book Number" << setw(20) << "Book Name" << setw(25) << "Author" << setw(21) << "Price\n";
	cout << " ===================================================================================\n";

	while (fp.read((char *)&bk, sizeof(book)))
	{
		bk.report();
	}
	fp.close();
	cout << "\n\n\n\n\n\n\t<Press any key to continue>";
	getch();
}

//***************************************************************
//    	FUNCTION TO ISSUE BOOK
//***************************************************************

void book_issue()
{
	char sn[6], bn[6];
	int found = 0, flag = 0;
	clrscr();
	cout << "\n\nBOOK ISSUE ...";
	cout << "\n\n\tEnter the Student's Admission no. : ";
	cin >> sn;
	fp.open("student.dat", ios::in | ios::out);
	fp1.open("book.dat", ios::in | ios::out);
	while (fp.read((char *)&st, sizeof(student)) && found == 0)
	{
		if (strcmpi(st.retadmno(), sn) == 0)
		{
			found = 1;
			if (st.rettoken() == 0)
			{
				cout << "\n\n\tEnter the book no. : ";
				cin >> bn;
				while (fp1.read((char *)&bk, sizeof(book)) && flag == 0)
				{
					if (strcmpi(bk.retbno(), bn) == 0)
					{
						bk.show_book();
						flag = 1;
						st.addtoken();
						st.getstbno(bk.retbno());
						int pos = -1 * sizeof(st);
						fp.seekp(pos, ios::cur);
						fp.write((char *)&st, sizeof(student));
						cout << "\n\n\t Book issued successfully.......\n\n";
						cout << "Please Note: Write current date in backside of book and submit within 15 days fine Rs. 1 for each day after 15 days period";
						cout << "\n\n\n\n\n\n\t<Press any key to continue>";
					}
				}
				if (flag == 0)
				{
					cout << "Book no does not exist !!!!!!";
					cout << "\n\n\n\n\n\n\t<Press any key to continue>";
				}
			}
			else
			{
				cout << "You have not returned the last book yet. ";
				cout << "\n\n\n\n\n\n\t<Press any key to continue>";
			}
		}
	}
	if (found == 0)
	{
		cout << "Student record not exist !!!!!!";
	}
	getch();
	fp.close();
	fp1.close();
}

//***************************************************************
//    	FUNCTION TO DEPOSIT BOOK
//***************************************************************

void book_deposit()
{
	char sn[6], bn[6];
	int found = 0, flag = 0, day, fine;
	clrscr();
	cout << "\n\nBOOK DEPOSIT ...";
	cout << "\n\n\tEnter the Student's Admission no. : ";
	cin >> sn;
	fp.open("student.dat", ios::in | ios::out);
	fp1.open("book.dat", ios::in | ios::out);
	while (fp.read((char *)&st, sizeof(student)) && found == 0)
	{
		if (strcmpi(st.retadmno(), sn) == 0)
		{
			found = 1;
			if (st.rettoken() == 1)
			{
				while (fp1.read((char *)&bk, sizeof(book)) && flag == 0)
				{
					if (strcmpi(bk.retbno(), st.retstbno()) == 0)
					{
						bk.show_book();
						flag = 1;
						cout << "\n\nBook deposited in no. of days : ";
						cin >> day;
						if (day > 15)
						{
							fine = (day - 15) * 1;
							cout << "\n\nFine has to be deposited : Rs " << fine;
						}
						st.resettoken();
						int pos = -1 * sizeof(st);
						fp.seekp(pos, ios::cur);
						fp.write((char *)&st, sizeof(student));
						cout << "\n\n\t Book deposited successfully.....";
						cout << "\n\n\n\n\n\n\t<Press any key to continue>";
					}
				}
				if (flag == 0)
				{
					cout << "Book no does not exist !!!!!!";
					cout << "\n\n\n\n\n\n\t<Press any key to continue>";
				}
			}
			else
			{
				cout << "No book is issued.... please check !!!!";
				cout << "\n\n\n\n\n\n\t<Press any key to continue>";
			}
		}
	}
	if (found == 0)
	{
		cout << "Student record not exist !!!!!";
		cout << "\n\n\n\n\n\n\t<Press any key to continue>";
	}
	getch();
	fp.close();
	fp1.close();
}

//***************************************************************
//       SECURITY FUNCTION
//***************************************************************

void security()
{
	clrscr();
}

//***************************************************************
//       INTRODUCTION FUNCTION
//***************************************************************

void intro()
{
	clrscr();
	for (int i = 6; i <= 12; i++)
	{
		gotoxy(33, i);
		cout << "|";
		gotoxy(55, i);
		cout << "|";
	}
	gotoxy(33, 5);
	cout << "-----------------------";
	gotoxy(35, 6);
	cout << "L I B R A R Y ";
	gotoxy(35, 9);
	cout << "M A N A G E M E N T ";
	gotoxy(35, 12);
	cout << "S Y S T E M ";
	gotoxy(33, 13);
	cout << "-----------------------";
	cout << "\n\n\n\n ";
	cout << "\n\n Made by ";
	cout << "\n\n YUVRAJ SINGH ";
	cout << "\n\n of ";
	cout << "\n\n 12th SCIENCE ";
	cout << "\n\n KENDRIYA VIDYALAYA COOCHBEHAR ";
	cout << "\n\n\n\n\n\n\t<Press any key to continue>";
	getch();
}

//***************************************************************
//    	ADMINISTRATOR MENU FUNCTION
//***************************************************************

void admin_menu()
{
	int ch2;
	clrscr();
	cout << "\n\n\n\n\t\t\tADMINISTRATOR MENU";
	cout << "\n\n\n\tOPTIONS FOR MAINTAINING STUDENT RECORDS";
	cout << "\n\n\t1. ADD A NEW STUDENT'S RECORD";
	cout << "\n\n\t2. DISPLAY ALL STUDENTS RECORD";
	cout << "\n\n\t3. DISPLAY A PARTICULAR STUDENT'S RECORD ";
	cout << "\n\n\t4. MODIFY A STUDENT'S RECORD";
	cout << "\n\n\t5. DELETE A STUDENT'S RECORD";
	cout << "\n\n\n\tOPTIONS FOR MAINTAINING BOOK RECORDS";
	cout << "\n\n\t6. ADD A NEW BOOK ";
	cout << "\n\n\t7. DISPLAY ALL BOOKS ";
	cout << "\n\n\t8. DISPLAY A PARTICULAR BOOK ";
	cout << "\n\n\t9. MODIFY A BOOK ";
	cout << "\n\n\t10. DELETE A BOOK ";
	cout << "\n\n\n\t11. BACK TO MAIN MENU";
	cout << "\n\n\n\tEnter Your Choice (1-11) : ";
	cin >> ch2;
	switch (ch2)
	{
	case 1:
		clrscr();
		write_student();
		break;
	case 2:
		display_alls();
		break;
	case 3:
	{
		char num[6];
		clrscr();
		cout << "\n\n\tPlease Enter The Admission No. : ";
		cin >> num;
		display_sps(num);
		break;
	}
	case 4:
		modify_student();
		break;
	case 5:
		delete_student();
		break;
	case 6:
		clrscr();
		write_book();
		break;
	case 7:
		display_allb();
		break;
	case 8:
	{
		char num[6];
		clrscr();
		cout << "\n\n\tPlease Enter The book No. : ";
		cin >> num;
		display_spb(num);
		break;
	}
	case 9:
		modify_book();
		break;
	case 10:
		delete_book();
		break;
	case 11:
		return;
	default:
		cout << "\a";
	}
	admin_menu();
}

//***************************************************************
//    	THE MAIN FUNCTION OF PROGRAM
//***************************************************************

void main()
{
	char ch;
	intro();
	do
	{
		clrscr();
		cout << "\n\n\n\n\t\t\tMAIN MENU";
		cout << "\n\n\n\t01. BOOK ISSUE";
		cout << "\n\n\t02. BOOK DEPOSIT";
		cout << "\n\n\t03. ADMINISTRATOR MENU";
		cout << "\n\n\t04. EXIT";
		cout << "\n\n\n\tEnter Your Choice (1-4) : ";
		ch = getche();
		switch (ch)
		{
		case '1':
			clrscr();
			book_issue();
			break;
		case '2':
			book_deposit();
			break;
		case '3':
			security();
			break;
		case '4':
			exit(0);
		default:
			cout << "\a";
		}
	} while (ch != '4');
}

//***************************************************************
//    			END OF PROJECT
//***************************************************************