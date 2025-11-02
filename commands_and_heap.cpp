#include "data_structures.hpp"
#include <iostream>
#include <time.h>
using namespace std;

// HEAP methods definitions

template <typename T>
int MaxHeap<T>::Heap_down(int i, vector<pair<T,string>> &v2, bool recent){
    int left = 2*i+1;
    int right = 2*i+2;
    int largest = i;
    // Get child which is larger than parent
    if(!recent){
        if((left<v2.size())){
            if(v2[left].first>v2[largest].first || (v2[left].first==v2[largest].first && v2[left].second < v2[largest].second))largest = left;
        } 

        if(right<v2.size()){
        if(v2[right].first>v2[largest].first || (v2[right].first==v2[largest].first && v2[right].second < v2[largest].second))largest = right;
        } 
    } else {
        if((left<v2.size())){
            if(v2[left].first>v2[largest].first)largest = left;
        } 

        if(right<v2.size()){
        if(v2[right].first>v2[largest].first)largest = right;
        } 
    }
    if(largest!=i){
        // Node is not greater than both children
        map_files.push(v2[largest].second,i);
        map_files.push(v2[i].second,largest);
        swap(v2[largest],v2[i]);
        // Recurse to further trickle down the node to its valid position
        return Heap_down(largest,v2,recent);
    }
    return i;
}


template <typename T>
int MaxHeap<T>::Heap_up(int i){
    if(i==0){
        return i;  // Node is already the root
    }
    int parent = (i-1)/2;
    while(i>0 && (v[parent].first<v[i].first || (v[parent].first==v[i].first && v[parent].second>v[i].second))){
        // Parent is prior/larger than node
        map_files.push(v[i].second,parent);
        map_files.push(v[parent].second,i);
        swap(v[parent],v[i]);
        i = parent;
        parent = (i-1)/2;
    }
    // Node's subtree has achieve valid heap property
    return i;
}

template <typename T>
void MaxHeap<T>::push(pair<T,string> p){
    size++;
    // New file was created and pushed to heap
    v.push_back(p);
    map_files.push(p.second,v.size()-1);
    Heap_up(v.size()-1);
}
template <typename T>
string MaxHeap<T>::front(){
    // Return maximum element of the heap
    if(v.size()==0)return "";
    return v[0].second;
}
template <typename T>
pair<T,string> MaxHeap<T>::pop(vector<pair<T,string>> &v2, bool recent){
    T garbage;
    if(v2.size()==0)return {garbage,""};  // Heap is empty
    if(v2.size()==1){
        size++;
        // Heap has only one element
        pair<T,string> res = v2[0];
        v2.pop_back();
        return res;
    }
    // Heap has more than one element
    size++;
    pair<T,string> res = v2[0];
    v2[0]=v2[v2.size()-1];
    v2.pop_back();
    Heap_down(0,v2,recent);
    return res;
}
template <typename T>
vector<pair<T,string>> MaxHeap<T>::top_n(int n, bool recent){
    // Return vector of maximum n entries
    vector<pair<T,string>> res;
    while(v.size()!=0 && res.size()<n){
        res.push_back(this->pop(v,recent));
    }
    for(auto c:res){
        this->push(c);
    }
    return res;
}
template <typename T>
void MaxHeap<T>::goTop(string filename, time_t time){
    // Current node trickles up till it becomes the root (used for modification time heap)
    int i = map_files.get(filename).first;
    v[i].first.first = time;
    if(i==0)return;
    int parent = (i-1)/2;
    map_files.push(v[i].second,0);
    while(i>0){
        map_files.push(v[parent].second,i);
        swap(v[parent],v[i]);
        i = parent;
        parent = (i-1)/2;
    }
}
template <typename T>
void MaxHeap<T>::increment(string filename){
    // Increment number of nodes of the file
    int i = map_files.get(filename).first;
    v[i].first++;
    Heap_up(i);
}

// COMMANDS definition

bool create(string filename, hashmap<string,Tree*> &filemap,MaxHeap<pair<time_t,int>> &modify_heap, MaxHeap<int> &size_heap){
    bool check = filemap.get(filename).second;
    if(check){
        // File with given name already exists
        cout << "File with provided name already exists.\n";
        return false;
    }
    // Create the tree
    Tree* filetree = new Tree(filename);
    filemap.push(filename,filetree);
    cout << "File " + filename + " was successfully created!\n";
    // Update the version map
    filetree->getVersionMap()->push(0,filetree->getActiveVersion());
    // Update the heaps
    modify_heap.push({{filetree->getActiveVersion()->getCreatedTime(),modify_heap.size},filename});
    size_heap.push({1,filename});
    return true;
}

bool read(string filename, hashmap<string,Tree*> &filemap){
    pair<Tree*,bool> tree_and_exists = filemap.get(filename);
    Tree* filetree = tree_and_exists.first;
    if(!tree_and_exists.second){
        // File with given name does not exist
        cout << "File with provided name does not exist.\n";
        return false;
    }
    // Print the content of the active version
    filetree->getActiveVersion()->printcontent();
    return true;
}

bool update(string filename, string content,hashmap<string,Tree*> &filemap, MaxHeap<pair<time_t,int>> &modify_heap, MaxHeap<int> &size_heap){
    pair<Tree*,bool> tree_and_exists = filemap.get(filename);
    Tree* filetree = tree_and_exists.first;
    if(!tree_and_exists.second){
        // File with given name does not exist
        cout << "File with provided name does not exist.\n";
        return false;
    }
    // Extract content from the input text line
    pair<string,bool> p =extract_text(content);
    if(!p.second){
        // Invalid content
        cout << "Please enter valid content in the format: UPDATE filename \"content\"\n";
        return false;
    }
    content=p.first;
    TreeNode* temp = filetree->getActiveVersion();
    if(temp->is_snapshotted()){
        // Create a new branch
        TreeNode* active = new TreeNode(content, filetree->getTotalVersions(), temp);
        filetree->setActiveVersion(active);
        filetree->setTotalVersions(filetree->getTotalVersions()+1);
        cout << "New branch with version ID " << filetree->getTotalVersions()-1 << " created because the active version was snapshotted.\n";
        filetree->getVersionMap()->push(filetree->getTotalVersions()-1,active);
        time_t now = time(nullptr);
        modify_heap.goTop(filename,time(&now));
        size_heap.increment(filename);
    } else {
        // Update the content
        temp->update_content(content);
        cout<< "Content updated successfully.\n";
        time_t now = time(nullptr);
        modify_heap.goTop(filename,time(&now));
    }
    return true;
}

bool insert(string filename, string content,hashmap<string,Tree*> &filemap, MaxHeap<pair<time_t,int>> &modify_heap, MaxHeap<int> &size_heap){
    // get the filetree and false if dont exist
    pair<Tree*,bool> tree_and_exists = filemap.get(filename);
    Tree* filetree = tree_and_exists.first;
    if(!tree_and_exists.second){
        cout << "File with provided name does not exist.\n";
        return false;
    }
    // Extract content from the input text line
    pair<string,bool> p =extract_text(content);
    if(!p.second){
        // Invalid content
        cout << "Please enter valid content in the format: INSERT filename \"content\"\n";
        return false;
    }
    content=p.first;
    // filter the content for quotes
    TreeNode* temp = filetree->getActiveVersion();
    if(temp->is_snapshotted()){
        // Create a new branch
        TreeNode* active = new TreeNode(filetree->getActiveVersion()->getContent()+content, filetree->getTotalVersions(), temp);
        filetree->setActiveVersion(active);
        filetree->setTotalVersions(filetree->getTotalVersions()+1);
        cout << "New branch with version ID " << filetree->getTotalVersions()-1 << " created because the active version was snapshotted.\n";
        filetree->getVersionMap()->push(filetree->getTotalVersions()-1,active);
        time_t now = time(nullptr);
        modify_heap.goTop(filename,time(&now));
        size_heap.increment(filename);
    } else {
        // Update the content
        temp->update_content(temp->getContent()+content);
        cout<< "Content updated successfully.\n";
        time_t now = time(nullptr);
        modify_heap.goTop(filename,time(&now));
    }
    return true;
}

bool snapshot(string filename, string message, hashmap<string,Tree*> &filemap){
    pair<Tree*,bool> tree_and_exists = filemap.get(filename);
    Tree* filetree = tree_and_exists.first;
    if(!tree_and_exists.second){
        // File with given name does not exist
        cout << "File with provided name does not exist.\n";
        return false;
    }
    // Extract message from the input text line
    pair<string,bool> p =extract_text(message);
    if(!p.second){
        cout << "Please enter valid message in the format: SNAPSHOT filename \"message\"\n";
        return false;
    }
    message=p.first;
    if(filetree->getActiveVersion()->is_snapshotted()){
        // Active version is already snapshotted
        cout << "The current active version of this file has already been snapshotted.\n";
        return false;
    } else {
        // Active version snapshotted successfully
        cout << "The active version was snapshotted successfully!\n";
        filetree->getActiveVersion()->snapshot(message);
        return true;
    }
}

bool rollback(string filename, int version_id,hashmap<string,Tree*> &filemap){
    pair<Tree*,bool> tree_and_exists = filemap.get(filename);
    Tree* filetree = tree_and_exists.first;
    if(!tree_and_exists.second){
        // File with given name does not exist
        cout << "File with provided name does not exist.\n";
        return false;
    }
    if(version_id==-1){
        // Go to parent
        TreeNode* temp = filetree->getActiveVersion()->getParent();
        if(temp==nullptr){
            // Active version is the root node
            cout << "Current branch has no valid parent.\n";
            return false;
        } else {
            // Rolled back to parent
            filetree->setActiveVersion(temp);
            cout << "Active branch rolled back to parent successfully.\n";
            return true;
        }
    }
    // Go to provided version ID
    pair<TreeNode*,bool> temp = filetree->getVersionMap()->get(version_id);
    if(!temp.second){
        // Provided version ID does not exist
        cout << "Branch with provided version ID does not exist.\n";
        return false;
    } else {
        // Active version updated to provided version ID
        filetree->setActiveVersion(temp.first);
        cout << "Active branch changed to branch with version ID " << version_id << " successfully.\n";
        return true;
    }
}

bool history(string filename, hashmap<string,Tree*> &filemap){
    pair<Tree*,bool> tree_and_exists = filemap.get(filename);
    Tree* filetree = tree_and_exists.first;
    if(!tree_and_exists.second){
        // File with given name does not exist
        cout << "File with provided name does not exist.\n";
        return false;
    }
    TreeNode* temp = filetree->getActiveVersion();
    if(!temp->is_snapshotted())temp=temp->getParent(); // Update the active version to parent if current active version is not snapshotted
    time_t time;
    string ts;
    while(temp!=nullptr){
        // Loop to parent and display snapshot time and message
        time = temp->getSnapshotTime();
        ts = ctime(&time);
        ts.pop_back();
        cout <<"Version ID: " << temp->getVersionID() << ", timestamp: " << ts << ", message: \"" << temp->getMessage() << "\"\n";
        temp = temp->getParent();
    }
    return true;
}

void recent_files(int num,MaxHeap<pair<time_t,int>> &heap){
    vector<pair<pair<time_t,int>,string>> res = heap.top_n(num, true);
    if(num==0){
        // Zero files were asked to be displayed
        cout << "Input should be positive integer.\n";
        return;
    }
    if(res.size()==0){
        // Zero files exist in the system
        cout << "No files exist in the system yet. Use CREATE command to create one.\n";
        return;
    }
    if(res.size()!=num){
        // Number of files in the system is less than the number of asked files
        if(res.size()==1)cout << "Only 1 file exists.\n";
        else cout << "Only " << res.size() << " files exist.\n";
    }
    time_t temp;
    for(auto c:res){
        // Output the files one by one
        temp = c.first.first;
        cout << "Filename: \""<<c.second << "\", last modified: "<< ctime(&temp);
    }
}

void biggest_trees(int num,MaxHeap<int> &heap){
    vector<pair<int,string>> res = heap.top_n(num, false);
    if(num==0){
        // Zero files were asked to be displayed
        cout << "Input should be positive integer.\n";
        return;
    }
    if(res.size()==0){
        // Zero files exist in the system
        cout << "No files exist in the system yet. Use CREATE command to create one.\n";
        return;
    }
    if(res.size()!=num){
        // Number of files in the system is less than the number of asked files
        if(res.size()==1)cout << "Only 1 file exists.\n";
        else cout << "Only " << res.size() << " files exist.\n";
    }
    time_t temp;
    for(auto c:res){
        // Output the files one by one
        cout << "Filename: \""<<c.second << "\", number of versions: "<< c.first<<"\n";
    }
}
