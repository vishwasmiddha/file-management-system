#include "data_structures.hpp"
#include <iostream>
using namespace std;
#include <vector>

// HASHMAP methods

template <typename T1, typename T2>
void hashmap<T1, T2>::push(T1 key, T2 value){
    int bucket = hash_function(key,buckets);  // get hash output of key
    if (hashmap_vector[bucket]==nullptr){
        // Address of the hash has zero nodes yet
        map_node<T1,T2>* node = new map_node(key,value);
        hashmap_vector[bucket]=node;
    } else {
        // Address of the hash has one or more nodes
        map_node<T1,T2>* temp = hashmap_vector[bucket];
        while(temp->next!=nullptr){
            // Traverse the chain while key does not match the nodes
            if(temp->key==key){
                // Update the value if the key matches the node key
                temp->value = value;
                return;
            }
            temp = temp->next;
        }
        if(temp->key==key){
            // Update the value if the key matches the node key
            temp->value = value;
            return;
        }
        // Insert the nodes at the last of the chain
        map_node<T1,T2>* node = new map_node(key,value,temp);
        temp->next = node;
    }
}

template <typename T1, typename T2>
pair<T2,bool> hashmap<T1, T2>::get(T1 key){
    int bucket = hash_function(key,buckets);  // Get the hash output of the key
    T2 garbage;  // declare placeholder key for returning garbage value
    if (hashmap_vector[bucket]==nullptr){
        // // return garbage value + false if hash address has no nodes
        return {garbage,false};
    } else {
        map_node<T1,T2>* temp = hashmap_vector[bucket];
        while(temp!=nullptr){
            // Traverse the chain while key does not match the nodes
            if(temp->key==key){
                // Return the value + true if key found
                return {temp->value,true};
            }
            temp = temp->next;
        }
        // return garbage value + false if key not found
        return {garbage,false};
    }
}
// Destructor for hashmap
template <typename T1, typename T2>
hashmap<T1,T2>::~hashmap() {
    for(int i=0;i<buckets;i++){
        map_node<T1,T2>* temp = hashmap_vector[i];
         map_node<T1,T2>* temp2;
        while(temp!=nullptr){
            temp2 = temp->next;
            delete temp;
            temp=temp2;
        }
    }
}

template class hashmap<int,TreeNode*>;
template class hashmap<string,Tree*>;
template class hashmap<string,int>;
