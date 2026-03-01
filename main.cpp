//
//  main.cpp
//  Team Project
//
// Creat by: all
// IDE: xcode
//

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include "Musical.h"
#include "Hashing.h"
#include "BST.h"
#include "StackADT.h"
using namespace std;

// Prototype
void fullmenu();
int getlineforFile(string);
void readfiles(std::string filename,Hashing<Musical*> *keyHash, Hashing<Musical*> *badHash, BinarySearchTree<Musical*>* keyTree, BinarySearchTree<Musical*>* keyTree2);
void insertMarange(BinarySearchTree<Musical*> *priTree, BinarySearchTree<Musical*> *secTree, Hashing<Musical*> *keyHash, Hashing<Musical*> *badHash);
bool primaryKeySearch(Hashing<Musical*> *keyHash,Musical * &dataOut);
bool secondary(BinarySearchTree<Musical*> *keyTree2);
bool specialDelete(BinarySearchTree<Musical*> *priTree, BinarySearchTree<Musical*> *secTree, Hashing<Musical*> *keyHash, Hashing<Musical*> *badHash,Stack<Musical*> *control);
bool deleteMarnger(BinarySearchTree<Musical*> *priTree, BinarySearchTree<Musical*> *secTree, Hashing<Musical*> *keyHash, Hashing<Musical*> *badHash,Stack<Musical*> *control);
bool UndoDelete(Stack<Musical*> *stack, Hashing<Musical*> *keyHash, Hashing<Musical*> *badHash,BinarySearchTree<Musical*> *priTree, BinarySearchTree<Musical*> *secTree);

//comprea with unique key
int compareMusical(Musical* lhs, Musical* rhs)
{
    if (lhs->getID() < rhs->getID())
        return -1;
    else if (lhs->getID() > rhs->getID())
        return 1;
    else
        return 0;
}
//pass as funciton pointer fo rehaseing
string extractKey(Musical* target)
{
    return target->getID();
}
/** =======================================================*/
/* display function is passed to inorder, preorder, postorder
 and breadth-first order traversal functions
 Pre: anItem
 Post: anItem
 */
void display(Musical* & anItem)
{
    //cout << "Displaying item - \n";
    cout << setw(10) << anItem->getID() << setw(50)
    << anItem->getTitle() << setw(14)
    << anItem->getDate() << setw(20)
    << anItem->getPerformer() << setw(17)
    << anItem->getTheatre() << setw(4)
    << anItem->getRate() << endl;
}


/** ====================================================== */
/* displayKey function is passed to mirror traversal function
 Pre: anItem, level-tree level
 Post: anItem
 Return:
 */
void displayKey(Musical* & anItem, int level)
{
    for (int i = 0; i < level; i++)
        cout << '\t';
    cout << "Level " << level << ". " << anItem->getID() << endl;
}

int compareKey(Musical* mus1, Musical* mus2)
{
    int result = 0;
    if (mus1->getID() < mus2->getID())
        result++;
    else if (mus1->getID() > mus2->getID())
        result--;
    return result;
}

int compareKey2(Musical* mus1, Musical* mus2)
{
    int result = 0;
    if (mus1->getTitle() < mus2->getTitle())
        result++;
    else if (mus1->getTitle() > mus2->getTitle())
        result--;
    return result;
}

int main()
{
    // FileName
    string filename = "data.txt";
    BinarySearchTree<Musical*> *keyTree = new BinarySearchTree<Musical*>;
    BinarySearchTree<Musical*> *keyTree2 = new BinarySearchTree<Musical*>;
    Hashing<Musical*> temp;
    int size = temp.NextPrime(getlineforFile(filename));
    Hashing<Musical*> _keyHash(size);              // Declare pointer to a class.
    Hashing<Musical*> *keyHash;
    keyHash= &_keyHash;
    
    Hashing<Musical*> _badHash(size);              // Declare pointer to a class.
    Hashing<Musical*> *badHash;
    badHash= &_badHash;
    
    readfiles(filename,keyHash,badHash,keyTree,keyTree2);
    Musical *dataOut;
    string choice;
    //for undo
    Stack<Musical*> *control = new Stack<Musical*>;
    fullmenu();
    cout << "\nEnter an option: ";
    while (cin>>choice)
    {
        if (choice.length() == 1)
        {
            switch (toupper(choice[0]))
            {
                case 'M':
                    cout << "Print unsorted list;\n";
                    keyHash->displayHash(extractKey);
                    break;
                case 'P':
                {
                    cout << "Sorted by primary key:\n";
                    keyTree->inOrder(display);
                    break;
                }
                case 'T':
                {
                    cout << "\nSorted by secondary key:\n";
                    keyTree2->inOrder(display);
                    break;
                }
                case 'Z':
                    cout << "Print indent trees\n";
                    cout << "Tree 1:\n";
                    keyTree->mirror(displayKey);
                    cout << endl;
                    cout << "Tree 2:\n";
                    keyTree2->mirror(displayKey);
                    cout << endl;
                    break;
                case 'S': //name = getValidInput();
                
                    if(primaryKeySearch(keyHash, dataOut))
                    {cout << " Found! \n";
                        display(dataOut);}
                    else{
                        cout << "Not Found!" << endl;
                    }
                    break;
                case 'N':
                    
                    if (secondary(keyTree2))
                        cout << "Found!\n";
                    else
                        cout << "Not found.\n";
                    break;
                
                case 'I':
                {
                     insertMarange(keyTree, keyTree2, keyHash, badHash);
                    break;
                }
                case 'D':
                {
                    if(deleteMarnger(keyTree, keyTree2, keyHash,badHash, control))
                        cout << "Deleted! " << endl;
                    else
                        cout << "NOT FOUND!" <<endl;
                    break;
                }
                    
                case 'U':
                {
                    if(UndoDelete(control,keyHash,badHash,keyTree,keyTree2))
                        cout << "UNDO SUCCESSED" << endl;
                    else
                        cout << "The list is empty!\n";
                    break;
                }
                    
                case 'R':
                {
                    if(specialDelete(keyTree, keyTree2, keyHash,badHash, control))
                        cout << "Success!" << endl;
                    else
                        cout << "Failed" << endl;
                    break;
                }
                case 'O':
                {
                    //save to file as an otpiton
                    keyHash->writetoFile("OutputChoice.txt");
                    while(!control->isEmpty())
                        control->pop(dataOut);
                    cout << "FILED SAVED" << endl;
                    break;
                    
                }
                case 'G':
                {
                    keyHash->displayHash(extractKey);
                    keyHash->Stat();
                    break;
                    
                }
                case 'B':
                {
                    badHash->displayHash(extractKey);
                    badHash->Stat();
                    break;
                    
                }
                    
                case 'H': fullmenu();
                    break;
                    
                case 'E':
                {
                    //save to file when exit
                    keyHash->writetoFile("Output.txt");
                    while(!control->isEmpty())
                        control->pop(dataOut);
                    cout << "FILED SAVED" << endl;
                    return 0;
                    break;
                }
                case 'A':
                    cout << "\nTeam No.3 \nProgrammer: Zixuan Chen & Peicong Wu & Peng Ge & \n\t\tMengxue Lei & Yuan Bian\n";
                    break;
                default:  cout << "Invalid option\n";
                    
            }
        }
        else
            cout << "Invalid option\n";
        cout << "\nEnter an option: ";
    }
    //    delete keyTree, keyTree2, targetItem, returnedItem;
    return 0;
}

// Function Definition
// Welcome Function

void welcome()
{
    cout << "**********************************************************" << endl;
}

// Print the Full Menu
void fullmenu()
{
    cout << "***************Muscial Menu*****************************\n"
    << "M - Print Unsorted list\n"
    << "P - Print the list by the ID of musical (inorder)\n"
    << "G - Print Good Hash Table and Statics\n"
    << "B - Print Bad Hash Table and Statics\n"
    << "T - Print the list by musical name\n"
    << "S - Search by the primary key (ID of the musical)\n" // iterative
    << "N - Search by the secondary key (musical name)\n"
    << "I - Insert a new musical\n"
    << "D - Delete the musicial\n"
    //  A - This is a hidden option to display developer's name
    << "H - Help: Show the meanu again \n"
    << "U - Undo Delete \n"
    << "R - Delete Root \n"
    << "O - Save to outfile \n"
    << "Z - Print Indent Tree \n"
    << "E - Exit. \n"
    << "**********************************************************"<< endl << endl;
}

// Read File
void readfiles(std::string filename,Hashing<Musical*> *keyHash,Hashing<Musical*> *badHash, BinarySearchTree<Musical*>* keyTree, BinarySearchTree<Musical*>* keyTree2)
{
    ifstream myfile;
    myfile.open (filename);
    if(!myfile)
    {
        cout << "Errors happened!\n";
        exit(EXIT_FAILURE);
    }
    string ID; //unique key formed by The first and last letter of title and the year
    string title; //secondry key
    string date;
    string performer;
    string theatre;
    string temp;
    double rate;
    while(getline(myfile, ID, ';'))
    {
        getline(myfile, title, ';');
        getline(myfile, date, ';');
        getline(myfile, performer, ';');
        getline(myfile, theatre,';');
        myfile >> rate;
        getline(myfile, temp);
        Musical *newmusic = new Musical(ID,title,date,performer,theatre,rate);
        keyTree->insert(newmusic, compareKey);
        keyTree2->insert(newmusic,compareKey2);
        keyHash->insert(newmusic, ID,"good",extractKey);
        badHash->insert(newmusic, ID,"bad",extractKey);
        
    }
    myfile.close();
}

bool primaryKeySearch(Hashing<Musical*> *keyHash, Musical * &dataOut)
{
    Musical *target = new Musical();
    string primaryKeyInput;
    cout << "Enter a Musical ID: ";

    cin >> primaryKeyInput;
    
    target->setID(primaryKeyInput);
    long index;
    if(keyHash->searchHash(dataOut, target, primaryKeyInput, index,"good", compareMusical))
        return true;
    return false;
}
bool secondary(BinarySearchTree<Musical*> *keyTree2)
{
    string   secondaryKeyInput;
    Musical *target = new Musical();
    cout << "Enter a Musical title: ";
    
cin.get();
getline(cin, secondaryKeyInput);
//Toy* targetItem = new Toy;
target->setTitle(secondaryKeyInput);
if (keyTree2->getEntry(target, display, compareKey2))
    return true;
    return false;
}
//delete root
bool specialDelete(BinarySearchTree<Musical*> *priTree, BinarySearchTree<Musical*> *secTree, Hashing<Musical*> *keyHash, Hashing<Musical*> *badHash,Stack<Musical*> *control)
{
    bool flag = false;
    Musical *dataOut;
    cout << "\n Delete root for primary tree\n";
    if(priTree->deleteRoot(dataOut)){
        control->push(dataOut);
        keyHash->deleteHash(dataOut, dataOut->getID(),"good");
        badHash->deleteHash(dataOut, dataOut->getID(),"bad");
        secTree->removeFromT2(dataOut,compareKey, compareKey2);
        display(dataOut);
        flag = true;
    }
    cout << "\n Delete root for secondary tree\n";
    if(secTree->deleteRoot(dataOut))
    {
        control->push(dataOut);
        keyHash->deleteHash(dataOut, dataOut->getID(),"good");
        badHash->deleteHash(dataOut, dataOut->getID(),"bad");
        priTree->removeFromT(dataOut, compareKey);
        display(dataOut);
    }
    return flag;
}
//delete item from detabase
bool deleteMarnger(BinarySearchTree<Musical*> *priTree, BinarySearchTree<Musical*> *secTree, Hashing<Musical*> *keyHash,Hashing<Musical*> *badHash, Stack<Musical*> *control)
{
    string key;
    cout << "--Please enter the key of musical you want to delete" << endl;
    cin >> key;
    Musical *dataOut;
    Musical *target = new Musical();
    target->setID(key);
    long index;
    if(!keyHash->searchHash(dataOut, target, key, index,"good",compareMusical))
        return false;
    keyHash->deleteHash(dataOut, key,"good");
    badHash->deleteHash(dataOut, key,"bad");
    priTree->removeFromT(dataOut, compareKey);
    secTree->removeFromT2(dataOut, compareKey, compareKey2);
    control->push(dataOut);
    return true;
}
//undo delete using stack
bool UndoDelete(Stack<Musical*> *stack, Hashing<Musical*> *keyHash, Hashing<Musical*> *badHash,BinarySearchTree<Musical*> *priTree, BinarySearchTree<Musical*> *secTree)
{
    Musical *item;
    
    if(stack->isEmpty()){
        
        return false;
        
    }
    stack->pop(item);
    priTree->insert(item, compareKey);
    secTree->insert(item, compareKey2);
    keyHash->insert(item, item->getID(),"good",extractKey);
    badHash->insert(item, item->getID(),"bad",extractKey);
    display(item);
    return true;
}
//count lines of file to get primer number size
int getlineforFile(string filename)
{
    ifstream infile;
    string line;
    int countLine = 0;
    infile.open(filename);
    if(!infile)
    {
        cout << "Errors happened!\n";
    }
    while(getline(infile,line))
        countLine++;
    infile.close();
    return countLine;
}
//insert
void insertMarange(BinarySearchTree<Musical*> *priTree, BinarySearchTree<Musical*> *secTree, Hashing<Musical*> *keyHash, Hashing<Musical*> *badHash)
{
string title,date,performer,theatre;
double rate;
    cin.get();
cout << "Please enter the title of new musical:\n";
getline(cin, title);
cout << "Please enter the date of new musical:(YYYY-MM-DD)\n";
getline(cin, date);
cout << "Please enter the performer of new musical:\n";
getline(cin, performer);
cout << "Please enter the theatre of new musical:\n";
getline(cin, theatre);
cout << "Please enter the rate of new musical:\n";
cin >> rate;
string ID = "";
ID += toupper(title[0]);
ID += toupper(title[title.length()-1]);
for (int i = 0; i < date.length();i++)
{
    if (date[i] != '-')
    {
        ID += date[i];
    }
}
Musical *newmusic = new Musical(ID,title,date,performer,theatre,rate);
long index;
    Musical *target = new Musical();
    Musical *dataOut = new Musical;
target->setID(ID);
if(keyHash->searchHash(dataOut, target, ID, index,"good",compareMusical))
{
    cout << ID << " already exists!" <<endl;
}
else
{
    priTree->insert(newmusic, compareKey);
    secTree->insert(newmusic,compareKey2);
    keyHash->insert(newmusic, ID,"good",extractKey);
    cout << ID << " Saved" << endl;
    }
}

