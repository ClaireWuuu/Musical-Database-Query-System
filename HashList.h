//
//  LinkedList ADT
//  22C_Team Project
//HashSizd inventory

#ifndef LinkedList_h
#define LinkedList_h
using namespace std;
template<class T>

class HashList
{
private:
    struct ListNode
    {
        T data;
        ListNode *next;
    };
    ListNode *head;
    int count;
    
public:
    HashList();
    T getEndItem();
    void insert(T);
    bool search(T,T&,int _compare(T,T));
    bool deleteNode(T);
    void displayList(string _extractKey(T)) const;
    int getCount();
    ~HashList();
    friend ostream &operator << (ostream &strm, const HashList &obj)
    {
        ListNode *pPre = obj.head;
        ListNode *pCur = pPre;
        while (pCur->next)
        {
            pCur = pCur->next;
            strm << *(pCur->data);
        }
        return strm;
        
    }
    //let College class access CollegeList function directly.
};
#endif /* CollegeList_hpp */

//display  linkedlist
template<class T>
void HashList<T>:: displayList(string _extractKey(T)) const
{
    ListNode *pPre = head;
    ListNode *pCur = pPre;
    int cnt = 1;
    while (pCur->next)
    {
        pCur = pCur->next;
        if(cnt!= count)
            cout << _extractKey(pCur->data) << " -> ";
        else
            cout << _extractKey(pCur->data) ;
        cnt++;
    }
    
}
//get current data
template<class T>
T HashList<T>:: getEndItem()
{
    ListNode *pPre = head;
    ListNode *pCur = pPre;
    if (pCur->next !=NULL)
    {
        pCur = pCur->next;
    }
    return pCur->data;
}


template<class T>
HashList<T>:: HashList()
{
    head = new ListNode;
    head -> next = nullptr;
    count = 0;
}
//Insert Node contains college information read from file
template<class T>
void HashList<T>::insert(T dataIn)
{
    ListNode *newNode = new ListNode;
    newNode -> data = dataIn;
    ListNode *pPre = head;
    ListNode *pCur = pPre -> next;
    //Traverse
    while(pCur != NULL && pCur -> data < dataIn)
    {
        pPre = pCur;
        pCur = pPre -> next;
        
    }
    pPre -> next = newNode;
    newNode -> next = pCur;
    //Update count;
    count++;
    
}

template<class T>
//delete node from list
bool HashList<T>:: deleteNode(T dataIn)
{
    ListNode *pPre = head;
    ListNode *pCur = pPre -> next;
    while(pCur != NULL && pCur -> data < dataIn)
    {
        pPre = pCur;
        pCur = pPre -> next;
    }
    if(pCur && pCur -> data == dataIn)
    {
        pPre -> next = pCur -> next;
        delete pCur;
        count--;
        return true;
    }
    return false;
}

//search for list
template<class T>
bool HashList<T>::search(T dataIn, T &dataOut,int _compare(T,T))
{
    
    ListNode *pCur = head -> next;
    while(pCur != NULL && _compare(pCur -> data, dataIn)==-1)
    {
        pCur = pCur -> next;
    }
    if(pCur != NULL && _compare(pCur -> data,dataIn)==0)
    {
        dataOut = pCur -> data;
        return true;
    }
    return false;
}

template<class T>
int HashList<T>::getCount()
{
    return count;
}
template<class T>
HashList<T>::~HashList()
{
    ListNode *pCur;   // To traverse the list
    ListNode *pNext;  // To point to the next node
    
    // Position nodePtr at the head of the list.
    pCur = head->next;
    
    // While pCur is not at the end of the list...
    while (pCur != NULL)
    {
        // Save a pointer to the next node.
        pNext = pCur -> next;
        
        // Delete the current node.
        //        cout << "DEBUG - Destructor: Now deleting node\n";
        delete pCur;
        
        // Position pCur at the next node.
        pCur = pNext;
    }
    //    cout << "DEBUG - Destructor: Now deleting the sentinel node\n "  << endl;
    delete head; // delete the sentinel node
    
}


