#include <iostream>
#include <string>
#include "data_structures.hpp"
#include <limits>
using namespace std;

bool command(hashmap<string,Tree*> &filemap, MaxHeap<pair<time_t,int>> &modify_heap, MaxHeap<int> &size_heap, bool &notover){
    string inputline,input="";
    vector<string> inputline2;
    int index1=0,index2;
    getline(cin,inputline);
    if(inputline.size()==0){
        // Empty input
        cout << "No input found. Valid commands are as follows:\nCREATE, READ, UPDATE, INSERT, SNAPSHOT, ROLLBACK, HISTORY, RECENT_FILES, BIGGEST_TREES and END.\n";
        return false;
    }
    index2=inputline.size()-1;
    while((inputline[index2]==' ')&&(index2!=0))index2--;
    if(index2==0){
        // Input consists of only whitespaces
        cout << "No input found. Valid commands are as follows:\nCREATE, READ, UPDATE, INSERT, SNAPSHOT, ROLLBACK, HISTORY, RECENT_FILES, BIGGEST_TREES and END.\n";
        return false;
    }
    while((index1<inputline.size())&&(inputline[index1]==' ')){
        index1++;
    }
    for(int i=index1;i<=index2;i++){
        if(inputline[i]!=' ')input+=inputline[i];
        else {
            // pushback segment of string whenever whitespace is encountered
            if(input!="")inputline2.push_back(input);
            input="";
        }
    }
    if(input!="")inputline2.push_back(input);
    input="";
    // inputline2 will contain vector of strings separated by whitespaces
    for(auto c:inputline2[0]){
        input+=tolower(c);
    }
    if(input=="create"){
        if(inputline2.size()!=2){
            // Invalid number of arguments
            cout << "Please enter a valid filename without any whitespaces as an argument in the format: CREATE filename\n";
            return false;
        } else {
            // Create new file
            input = inputline2[1];
            return create(input,filemap,modify_heap,size_heap);
        }
    } else if (input=="read"){
        if(inputline2.size()!=2){
            // Invalid number of arguments
            cout << "Please enter a valid filename without any whitespaces as an argument in the format: READ filename\n";
            return false;
        } else {
            // Display content of active version
            input = inputline2[1];
            return read(input,filemap);
        }
    } else if (input=="insert"){
        if(inputline2.size()<3){
            // Invalid number of arguments
            cout << "Please enter valid filename and content in the format: INSERT filename content\n";
            return false;
        } else {
            // Insert content to active version of file
            return insert(inputline2[1],inputline.substr(index1),filemap,modify_heap,size_heap);
        }
    } else if (input=="update"){
        if(inputline2.size()<3){
            // Invalid number of arguments
            cout << "Please enter valid filename and content in the format: UPDATE filename content\n";
            return false;
        } else {
            // Update the content of the active version of the file
            return update(inputline2[1],inputline.substr(index1),filemap,modify_heap,size_heap);
        }
    } else if (input=="snapshot"){
        if(inputline2.size()<3){
            // Invalid number of arguments
            cout << "Please enter valid filename and message in the format: SNAPSHOT filename message\n";
            return false;
        } else {
            // Snapshot the current version of the file
            return snapshot(inputline2[1],inputline,filemap);
        }
    } else if (input=="rollback"){
        if(inputline2.size()<2||inputline2.size()>3){
            // Invalid number of arguments
            cout << "Please enter valid filename and version ID (optional) in the format: ROLLBACK filename version_id\n";
            return false;
        } else if (inputline2.size()==3) {
            if(!valid_int(inputline2[2])){
                // Invalid version ID or too large version ID passed
                cout << "Please enter a valid non-negative integer for the version ID.\n";
                return false;
            } else {
                // Version ID was provided, go to given version of file
                return rollback(inputline2[1],stoi(inputline2[2]),filemap);
            }
        } else {
            // Version ID was not provied, go to parent of current active version
            return rollback(inputline2[1],-1,filemap);
        }
    } else if (input=="history"){
        if(inputline2.size()!=2){
            // Invalid number of arguments
            cout << "Please enter a valid filename without any whitespaces as an argument.\n";
            return false;
        } else {
            // Display all file versions from the current active version to the root version
            return history(inputline2[1],filemap);
        }
    } else if (input=="recent_files"){
        if(inputline2.size()!=2){
            // Invalid number of arguments
            cout << "Please enter valid positive integer as the number of files in the format: RECENT_FILES num\n";
            return false;
        } else {
            if(!valid_int(inputline2[1])){
                // Invalid number of files or too large number of files
                cout << "Please enter valid positive integer as the number of files in the format: RECENT_FILES num\n";
                return false;
            } else {
                // Display top num recently modified files
                int num = stoi(inputline2[1]);
                recent_files(num,modify_heap);
                return true;
            }
        }
        return true;
    } else if (input=="biggest_trees"){
        if(inputline2.size()!=2){
            // Invalid number of arguments
            cout << "Please enter valid positive integer as the number of files in the format: BIGGEST_TREES num\n";
            return false;
        } else {
            if(!valid_int(inputline2[1])){
                // Invalid number of files or too large number of files
                cout << "Please enter valid positive integer as the number of files in the format: BIGGEST_TREES num\n";
                return false;
            } else {
                // Display top num files with most versions
                int num = stoi(inputline2[1]);
                biggest_trees(num,size_heap);
                return true;
            }
        }
    } else if(input=="end") {
        // Program finished
        notover=false;
        return true;
    } else {
        // Command not recognised
        cout << "Invalid command or number of arguments! Valid commands are as follows:\nCREATE, READ, UPDATE, INSERT, SNAPSHOT, ROLLBACK, HISTORY, RECENT_FILES, BIGGEST_TREES and END.\n";
        return false;
    }
}

int main(){
    cout << "Welcome to the Time-Traveling File System! You can use this simulation to store different versions of your files.\nValid commands are as follows:\nCREATE, READ, UPDATE, INSERT, SNAPSHOT, ROLLBACK, HISTORY, RECENT_FILES, BIGGEST_TREES and END.\nStart by creating a file with the CREATE command in the format: CREATE filename\n";

    // This map will store all {filename, Tree*} key-value pairs for easy access to the Tree through the filename.
    hashmap<string,Tree*> filemap(10000);
    // This heap will store all the {filename, modified_time} pairs with the top element being the most recently modified file.
    MaxHeap<pair<time_t,int>> modify_heap;
    // This heap will store all the {filename, Tree size} pairs with the top element having the highest number of nodes.
    MaxHeap<int> size_heap;
    // This boolean indicates that the last command entered by the user was not "END"
    bool notover = true;
    while(notover)command(filemap,modify_heap,size_heap,notover);
    cout << "Program over! Goodbye!";
}