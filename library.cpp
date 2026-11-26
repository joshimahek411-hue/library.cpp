#include <iostream>
#include <string>
using namespace std;

class LibraryItem
{
private:
    string title;
    string author;
    string dueDate;

public:
    LibraryItem(string t, string a, string d)
    {
        title = t;
        author = a;
        dueDate = d;
    }

    string getTitle()
    {
        return title;
    }

    string getAuthor()
    {
        return author;
    }

    string getDueDate()
    {
        return dueDate;
    }

    void setTitle(string t)
    {
        title = t;
    }

    void setAuthor(string a)
    {
        author = a;
    }

    void setDueDate(string d)
    {
        dueDate = d;
    }

    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() const = 0;

    virtual ~LibraryItem()
    {
    }
};

class Book : public LibraryItem
{
public:
    Book(string t, string a, string d)
        : LibraryItem(t, a, d)
    {
    }

    void checkOut() override
    {
        cout << "Book checked out successfully!" << endl;
    }

    void returnItem() override
    {
        cout << "Book returned successfully!" << endl;
    }

    void displayDetails() const override
    {
        cout << "Book Details" << endl;
    }
};

class DVD : public LibraryItem
{
public:
    DVD(string t, string a, string d)
        : LibraryItem(t, a, d)
    {
    }

    void checkOut() override
    {
        cout << "DVD checked out successfully!" << endl;
    }

    void returnItem() override
    {
        cout << "DVD returned successfully!" << endl;
    }

    void displayDetails() const override
    {
        cout << "DVD Details" << endl;
    }
};

class Magazine : public LibraryItem
{
public:
    Magazine(string t, string a, string d)
        : LibraryItem(t, a, d)
    {
    }

    void checkOut() override
    {
        cout << "Magazine checked out successfully!" << endl;
    }

    void returnItem() override
    {
        cout << "Magazine returned successfully!" << endl;
    }

    void displayDetails() const override
    {
        cout << "Magazine Details" << endl;
    }
};

int main()
{
    LibraryItem* libraryItems[50];
    int count = 0;
    int choice;

    do
    {
        cout << "\n===== Library Management System =====" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Add DVD" << endl;
        cout << "3. Add Magazine" << endl;
        cout << "4. Display Items" << endl;
        cout << "5. Search Item" << endl;
        cout << "6. Check Out Item" << endl;
        cout << "7. Return Item" << endl;
        cout << "8. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        try
        {
            if (choice == 1 || choice == 2 || choice == 3)
            {
                if (count >= 50)
                {
                    throw "Library is full!";
                }

                string title, author, dueDate;

                cin.ignore();

                cout << "Enter title: ";
                getline(cin, title);

                cout << "Enter author: ";
                getline(cin, author);

                cout << "Enter due date: ";
                getline(cin, dueDate);

                if (title.empty() || author.empty())
                {
                    throw "Title and author cannot be empty!";
                }

                if (choice == 1)
                {
                    libraryItems[count] = new Book(title, author, dueDate);
                }
                else if (choice == 2)
                {
                    libraryItems[count] = new DVD(title, author, dueDate);
                }
                else if (choice == 3)
                {
                    libraryItems[count] = new Magazine(title, author, dueDate);
                }

                count++;

                cout << "Item added successfully!" << endl;
            }

            else if (choice == 4)
            {
                if (count == 0)
                {
                    cout << "No items available!" << endl;
                }
                else
                {
                    for (int i = 0; i < count; i++)
                    {
                        cout << "\nItem " << i + 1 << endl;
                        cout << "Title: "
                             << libraryItems[i]->getTitle() << endl;

                        cout << "Author: "
                             << libraryItems[i]->getAuthor() << endl;

                        cout << "Due Date: "
                             << libraryItems[i]->getDueDate() << endl;

                        libraryItems[i]->displayDetails();
                    }
                }
            }

            else if (choice == 5)
            {
                string searchTitle;
                bool found = false;

                cin.ignore();

                cout << "Enter title to search: ";
                getline(cin, searchTitle);

                for (int i = 0; i < count; i++)
                {
                    if (libraryItems[i]->getTitle() == searchTitle)
                    {
                        cout << "Item found!" << endl;
                        cout << "Title: "
                             << libraryItems[i]->getTitle() << endl;

                        cout << "Author: "
                             << libraryItems[i]->getAuthor() << endl;

                        found = true;
                    }
                }

                if (found == false)
                {
                    cout << "Item not found!" << endl;
                }
            }

            else if (choice == 6)
            {
                int number;

                cout << "Enter item number to check out: ";
                cin >> number;

                if (number >= 1 && number <= count)
                {
                    libraryItems[number - 1]->checkOut();
                }
                else
                {
                    cout << "Invalid item number!" << endl;
                }
            }

            else if (choice == 7)
            {
                int number;

                cout << "Enter item number to return: ";
                cin >> number;

                if (number >= 1 && number <= count)
                {
                    libraryItems[number - 1]->returnItem();
                }
                else
                {
                    cout << "Invalid item number!" << endl;
                }
            }

            else if (choice == 8)
            {
                cout << "Thank you for using Library System!" << endl;
            }

            else
            {
                cout << "Invalid choice!" << endl;
            }
        }

        catch (const char* error)
        {
            cout << "Error: " << error << endl;
        }

        catch (...)
        {
            cout << "Something went wrong!" << endl;
        }

    } while (choice != 8);

    for (int i = 0; i < count; i++)
    {
        delete libraryItems[i];
    }

    return 0;
}