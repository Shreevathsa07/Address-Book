# 📒 Address Book

A menu-driven C-based Address Book application for creating, searching, editing, deleting, listing and storing contact information using file handling.

## 📌 Overview

The Address Book project is a contact management application developed in C.

It allows users to maintain contact information including:

- Name
- Phone number
- Email address

The application stores contacts in memory during execution and provides file handling functionality to save contacts to `contacts.txt` and load them when the application starts.

## ✨ Features

- Create contacts
- Search contacts
- Edit contacts
- Delete contacts
- List all contacts
- Save contacts to a file
- Load contacts from a file
- Name validation
- Phone number validation
- Email validation
- Duplicate phone number prevention
- Duplicate email prevention
- Multiple-space normalization in names
- Input validation
- Persistent contact storage

## 🛠️ Technologies Used

- C Programming
- Structures
- Arrays
- Functions
- String Handling
- File Handling
- Input Validation
- Standard C Library

## 📋 Contact Information

Each contact contains:

```text
Name
Phone Number
Email
```

The Address Book can store up to:

```text
100 contacts
```

## 📋 Application Menu

The application provides the following menu:

```text
=========================================
         ADDRESS BOOK MENU
=========================================
1. Create Contact
2. Search Contact
3. Edit Contact
4. Delete Contact
5. List Contacts
6. Save Contacts and Exit
=========================================
```

## ➕ Create Contact

The user can create a new contact by entering:

```text
Name
Phone Number
Email
```

The information is validated before the contact is added to the Address Book.

## 🔎 Search Contact

Contacts can be searched using:

1. Name
2. Phone Number
3. Email

If multiple contacts have the same name, the application displays the matching contacts and allows the user to select the required contact.

## ✏️ Edit Contact

An existing contact can be edited by searching for it and selecting one of the following:

```text
1. Name
2. Phone Number
3. Email
```

The new information is validated before updating the contact.

## 🗑️ Delete Contact

A contact can be deleted after searching for it.

The application asks for confirmation:

```text
Are you sure you want to delete? (Y/N)
```

If confirmed, the contact is removed and the remaining contacts are shifted accordingly.

## 📋 List Contacts

All stored contacts can be displayed in a formatted table:

```text
S.No    Name                     Phone           Email
```

## 🔐 Input Validation

### Name Validation

The name:

- Accepts alphabets
- Accepts spaces
- Requires at least one alphabetic character
- Rejects numbers
- Rejects special characters

Multiple consecutive spaces or tabs are normalized.

For example:

```text
Shree    Vathsa
```

can be normalized to:

```text
Shree Vathsa
```

### Phone Number Validation

The phone number:

- Must contain exactly 10 digits
- Must contain only numeric characters
- Must start with a digit from `6` to `9`
- Must be unique

### Email Validation

The email validation checks:

- Exactly one `@`
- At least one `.`
- No spaces
- Lowercase alphabetic characters
- Valid position of `@`
- Valid position of `.`
- `@` and `.` cannot be placed incorrectly

Duplicate email addresses are also prevented.

## 💾 File Handling

The application uses:

```text
contacts.txt
```

for persistent storage.

### Saving Contacts

Contacts are stored in comma-separated format:

```text
Name,Phone,Email
```

Example:

```text
Shree Vathsa,9876543210,shreevathsa@gmail.com
```

### Loading Contacts

When the application starts, existing contacts are loaded from `contacts.txt`.

This allows contacts to remain available between program executions.

## 📁 Project Structure

```text
Address-Book/
│
├── main.c
├── contact.c
├── contact.h
├── file.c
├── file.h
└── contacts.txt
```

### File Description

| File | Purpose |
|------|---------|
| `main.c` | Displays the menu and controls program flow |
| `contact.c` | Contact creation, searching, editing, deletion and validation |
| `contact.h` | Contact and AddressBook structures and function declarations |
| `file.c` | Saving and loading contacts |
| `file.h` | File handling function declarations |
| `contacts.txt` | Persistent contact data |

## 🧠 Data Structures

The project uses structures to represent contacts.

```c
typedef struct
{
    char name[50];
    char phone[20];
    char email[50];
} Contact;
```

The Address Book stores multiple contacts in an array.

```c
typedef struct
{
    Contact contacts[100];
    int contactCount;
} AddressBook;
```

## 🎯 Learning Outcomes

This project provided practical experience with:

- Structures in C
- Arrays of structures
- String manipulation
- File handling
- Searching
- Editing records
- Deleting records
- Input validation
- Modular programming
- Persistent data storage

## 🚀 Future Scope

Possible improvements include:

- Alphabetical sorting of contacts
- More advanced search options
- Additional contact fields
- Improved email validation
- Contact import/export
- Backup and restore functionality
- Graphical user interface

## 👤 Author

**Shree Vathsa**

GitHub: [@Shreevathsa07](https://github.com/Shreevathsa07)
