#include <iostream>
#include "data_structures.hpp"

// Check if provided string is a valid non zero integer within <=10^9 bounds to avoid overflow
bool valid_int(std::string s){
    if(s.size()==0)return false;
    for(auto c:s){
        if(((c-'0')<0)||((c-'0')>9))return false;
    }
    if((s.size()>=10)&&(s!="1000000000")){
        cout << "Too large integer! ";
        return false;
    }
    
    return true;
}

// Extract the content/message
pair<string,bool> extract_text(string &content){
    string filteredcontent;
    int p1=-1;
    int spacecount=0;
    for(int i=1;i<content.size();i++){
        if(content[i]!=' '&&spacecount<1&&content[i-1]==' '){
            // First whitespace chain encountered
            spacecount++;
        } else if (content[i]!=' '&&content[i-1]==' '){
            // Second whitespace chain encountered
            p1=i;
            break;
        }
    }
    if(p1==-1){
        // Empty content/message
        return {"",false};
    }
    filteredcontent=content.substr(p1,max(0,static_cast<int>(content.size()-p1)));
    return {filteredcontent,true};
}

int hash_function(int input, int buckets){
    // Hash function for integer input
    return input%buckets;
}

// Hash function for string input
int hash_function(string input, int buckets){
    int hash=0;
    for(auto c:input){
        hash = ((hash*53)%buckets + c)%buckets;
    }
    return hash;
}

