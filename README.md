# **Time-Travelling File System**

### **Author: Vishwas Middha**

1. ##### **Introduction**

This project implements an in-memory version control system - similar to Git. It can handle versions of files with branching in a tree-like fashion. It can be utilised as a prototype for a more polished system for file control.



##### 2\. **System Architecture**

The System utilizes the following data structures for operations:

* **Tree:** Each file will have its own Tree data structure, where each node will hold an instance of the file (or a version).
* **HashMap:** The hashmap used in this project is implemented with a simple modulus hash function and chaining for collision handling. The bucket size is fixed at 10^4.
* **Heap:** Two heaps are used in this project is implemented for handling most recent files and files with most versions.

##### 

##### **3. System Commands**

Upon executing the program, a welcome message will display. The user can start entering commands.

The System will take commands one-by-one, one per line through stdin. The commands must follow the provided syntax, or an error will be thrown(but you can enter the valid command after the error. The program will continue.)

After taking a valid command, the program will either display the output, a confirmation message, or an error. Then, the user can enter the next command. The program will loop till the user ends the program with the ***END*** command.

Note that the commands are case insensitive, however, for consistency, all confirmations and errors will contain the commands in all CAPS.



The valid commands in the system are:



1. **CREATE:** This command will create a new file in the system. The root version of the file will have empty content and will be snapshotted by default. The snapshot message of the root version will be empty.

* **Condition:** File with same name must not exist in the system. The filename should not contain any whitespaces and should be of non-zero length.
* **Arguments:** One - file name (string)
* **Syntax**: "CREATE filename"



**2. READ:** This command will read the contents of the current active version of the file.

* **Condition:** File with the provided name must already exists
* **Arguments:** One - file name (string)
* **Syntax:** "READ filename"



**3.** **UPDATE:** This command will replace the content of the current active version of the file with the provided content.

* **Condition:** File with the provided name already exists. The provided content should be of non-zero length (but it can contain whitespaces.) The first character of the content cannot be a whitespace.
* **Arguments:** Two - file name (string), content (string).
* \*\*Syntax: "\*\*UPDATE filename content"
* **Note:** The content will start from the first non-whitespace character after the filename. Note that all the trailing whitespaces at the end of the command will also be considered a part of the content. If the current version of the file has been snapshotted, the command will create a child of the active version, whose content will be the provided content in the input, and the child will become the active version.



**4. INSERT:** This command will concatenate the provided content at the end of the content of the active version of the file.

* **Condition:** File with the provided name already exists. The provided content should be of non-zero length (but it can contain whitespaces.) The first character of the content cannot be a whitespace.
* **Arguments:** Two - file name (string), content (string).
* **Syntax:** "INSERT filename content"
* **Note:** The content will start from the first non-whitespace character after the filename. Note that all the trailing whitespaces at the end of the command will also be considered a part of the content. If the current version of the file has been snapshotted, the command will create a child of the active version, whose content will be the content of the original active version + the provided content in the input, and the child will become the active version.



**5. SNAPSHOT:** This command will snapshot the current active version of the file, rendering its content immutable. The provided message will be saved as the snapshot message of the file version.

* **Condition:** File with the provided name already exists. The provided message should be of non-zero length (but it can contain whitespaces.) The first character of the message cannot be a whitespace. The active version of the file must not have been snapshotted already.
* **Arguments:** Two - file name (string), message (string).
* **Syntax:** "SNAPSHOT filename message"
* **Note:** The message will start from the first non-whitespace character after the filename. Note that all the trailing whitespaces at the end of the command will also be considered a part of the message. If the active version has already been snapshotted, an error message will be displayed.



**6. ROLLBACK:** This command will change the active version pointer of the provided file to either the parent of the active version (if no version ID is provided), or to the file version with the provided ID.

* **Condition:** File with the provided name already exists. The provided version ID should be a non-negative integer <= 10^9. A version with the provided version ID should exist. If no version ID is provided, the active version should not be the root.
* **Arguments:** Two - file name (string), version ID(integer, optional).
* **Syntax:** "ROLLBACK filename version ID" OR "ROLLBACK filename"
* **Note:** The version ID of the root is assigned as zero. Upon creation of further branches, the version IDs are allotted incrementally, which will be provided upon creation of the node through a confirmation message. If a version corresponding to the provided version ID does not exist, an error message will be displayed.



**7. HISTORY:** This command will print a list of all snapshotted versions in the path from the current active version to the root version of the file. The order is from most recently snapshotted to the earliest snapshotted (chronological). For each node, the version ID, timestamp, and snapshot message will be provided.

* **Condition:** File with the provided name already exists.
* **Arguments:** One - file name (string)
* **Syntax:** "HISTORY filename"



**8. RECENT\_FILES:** This command will list top "num" recently modified files from most recently modified to earliest modified.

* **Condition:** At least one file must exist in the system. The provided integer should be positive and <= 10^9.
* **Arguments:** One - num (integer)
* **Syntax:** "RECENT\_FILES num"
* **Note:** The following commands are considered a modification - CREATE, UPDATE and INSERT. Using ROLLBACK or SNAPSHOT will not modify the file. Two files modified within the same second will still be in order of recently modified to earliest modified. If number of files is lesser than num, all the files will be displayed. All timestamps follow Indian Standard Time(IST).
* 



**9. BIGGEST\_TREES:** This command will list top "num" files with the most number of file versions in descending order.

* **Condition:** At least one file must exist in the system. The provided integer should be positive and <= 10^9.
* **Arguments:** One - num (integer)
* **Syntax:** "BIGGEST\_TREES num"
* **Note:** The following commands are considered a modification - CREATE, UPDATE and INSERT. Using ROLLBACK or SNAPSHOT will not modify the file. If number of files is lesser than num, all the files will be displayed.
* **Tiebreaker:** If two or more files have the same number of versions, these files are displayed in **LEXOGRAPHICAL** order(determined by the ASCII values for precedence).



**10. END:** This command will end the program.

* **Condition:** None
* **Arguments:** None
* **Syntax:** "END"





##### **4. Assumptions and Limitations**

All the major assumptions for each command have been provided in the above section. The program will reasonably provide an error message for invalid inputs so that the user can understand the issue. The basic assumptions are:

1. The name of a file does not contain any whitespaces.
2. All integers in the input should be in the range 0 <= num <= 10^9.
3. No two files have the same name.
4. The content of a file cannot begin with a whitespace.
5. Number of commands should be reasonable ( less than 10^6 is recommended )
6. Multiple whitespaces between command name and argument will be considered as single whitespace, and all whitespaces before the command name will be ignored.
7. Only one command is entered in one line.
8. The name of a file is case sensitive.

Note that all the files are in-memory and will be deleted upon ending the program.



##### **5. Example run**

###### **Input:**

CREATE file1

CREATE file2

INSERT file1 hi

SNAPSHOT file1 msg1

UPDATE file1 hello

SNAPSHOT file1 msg2

HISTORY file1

READ file1

ROLLBACK file1 1

READ file1

RECENT\_FILES 2

BIGGEST\_TREES 2

END



###### **Output:**

Welcome to the Time-Traveling File System! You can use this simulation to store different versions of your files.

Valid commands are as follows:

CREATE, READ, UPDATE, INSERT, SNAPSHOT, ROLLBACK, HISTORY, RECENT\_FILES, BIGGEST\_TREES and END.

Start by creating a file with the CREATE command in the format: CREATE filename

File file1 was successfully created!

File file2 was successfully created!

New branch with version ID 1 created because the active version was snapshotted.

The active version was snapshotted successfully!

New branch with version ID 2 created because the active version was snapshotted.

The active version was snapshotted successfully!

Version ID: 2, timestamp: Thu Sep 11 02:41:15 2025, message: "msg2"

Version ID: 1, timestamp: Thu Sep 11 02:41:15 2025, message: "msg1"

Version ID: 0, timestamp: Thu Sep 11 02:41:15 2025, message: "File file1 was created."

hello

Active branch changed to branch with version ID 1 successfully.

hi

Filename: "file1", last modified: Thu Sep 11 02:41:15 2025

Filename: "file2", last modified: Thu Sep 11 02:41:15 2025

Filename: "file1", number of versions: 3

Filename: "file2", number of versions: 1

Program over! Goodbye!



##### **6. Compiling instructions**

Make sure you have g++(C++17 or above) installed. Run the bash file run.sh in terminal.



For Linux/macOS:

Make the bash file executable with the command:

chmod +x run.sh

Then run it either in interactive mode:

./run.sh

Or use an input file (keep it in the same directory as this README file):

./run.sh input.txt



----------------------------------------------------------------END----------------------------------------------------------------------







Developed as part of COL106 Fall 2025, project on implementation of Heaps, Trees and hash maps.

