#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

void clearInputBuffer()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void createFile(const string& fileName)
{
    ofstream fout(fileName);
    if (!fout.is_open())
    {
        cout << "Error: cannot create file." << endl;
        return;
    }

    cout << "Enter number of students to add: ";
    int n;
    while (!(cin >> n) || n <= 0)
    {
        cout << "Invalid value. Enter positive integer: ";
        clearInputBuffer();
    }
    clearInputBuffer();

    for (int i = 0; i < n; i++)
    {
        string surname;
        int g1, g2, g3;

        cout << "Enter surname: ";
        getline(cin, surname);

        cout << "Enter three grades (integer 1–5): ";
        while (!(cin >> g1 >> g2 >> g3) || g1 < 1 || g1 > 5 || g2 < 1 || g2 > 5 || g3 < 1 || g3 > 5)
        {
            cout << "Invalid grades. Enter again (1–5 each): ";
            clearInputBuffer();
        }
        clearInputBuffer();

        fout << surname << " " << g1 << " " << g2 << " " << g3 << "\n";
    }

    cout << "File successfully created." << endl;
}

void viewFile(const string& fileName)
{
    ifstream fin(fileName);
    if (!fin.is_open())
    {
        cout << "Error: cannot open file." << endl;
        return;
    }

    cout << "\n===== FILE CONTENT =====\n";

    string surname;
    int g1, g2, g3;

    bool empty = true;

    while (fin >> surname >> g1 >> g2 >> g3)
    {
        empty = false;
        cout << surname << "  " << g1 << "  " << g2 << "  " << g3 << endl;
    }

    if (empty)
        cout << "(File is empty)" << endl;

    cout << "========================\n";
}

void appendRecord(const string& fileName)
{
    ofstream fout(fileName, ios::app);
    if (!fout.is_open())
    {
        cout << "Error: cannot open file." << endl;
        return;
    }

    string surname;
    int g1, g2, g3;

    cout << "Enter surname: ";
    getline(cin, surname);

    cout << "Enter three grades (1–5): ";
    while (!(cin >> g1 >> g2 >> g3) || g1 < 1 || g1 > 5 || g2 < 1 || g2 > 5 || g3 < 1 || g3 > 5)
    {
        cout << "Invalid input. Enter grades again: ";
        clearInputBuffer();
    }
    clearInputBuffer();

    fout << surname << " " << g1 << " " << g2 << " " << g3 << "\n";

    cout << "Record added successfully." << endl;
}

void showMenu()
{
    cout << "\n========== MENU ==========\n";
    cout << "1. Create new file\n";
    cout << "2. View file\n";
    cout << "3. Add new student\n";
    cout << "0. Exit\n";
    cout << "Choose option: ";
}

int main()
{
    string fileName;

    cout << "Enter file name: ";
    getline(cin, fileName);

    int choice;

    do {
        showMenu();

        while (!(cin >> choice))
        {
            cout << "Invalid input. Enter a number: ";
            clearInputBuffer();
        }
        clearInputBuffer();

        switch (choice)
        {
        case 1:
            createFile(fileName);
            break;
        case 2:
            viewFile(fileName);
            break;
        case 3:
            appendRecord(fileName);
            break;
        case 0:
            cout << "Exiting..." << endl;
            break;
        default:
            cout << "Invalid option. Try again." << endl;
        }

    } while (choice != 0);

    return 0;
}
