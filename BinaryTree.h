// Binary tree abstract base class
// Created by A. Student
// Modified by: Ge Peng

#ifndef _BINARY_TREE
#define _BINARY_TREE

#include "BinaryNode.h"
#include "Queue.h"
#include "StackADT.h"

template<class ItemType>
class BinaryTree
{
protected:
    BinaryNode<ItemType>* rootPtr;        // ptr to root node
    int count;                            // number of nodes in tree
    
public:
    // "admin" functions
    BinaryTree() {rootPtr = 0; count = 0;}
    BinaryTree(const BinaryTree<ItemType> & tree){ }
    virtual ~BinaryTree() { destroyTree(rootPtr); }
    //BinaryTree & operator = (const BinaryTree & sourceTree);  // ??
    
    // common functions for all binary trees
    bool isEmpty() const    {return count == 0;}
    int size() const        {return count;}
    void clear()            {destroyTree(rootPtr); rootPtr = 0; count = 0;}
    // recursive preorder traversal
    void preOrder(void visit(ItemType &)) const {_preorder(visit, rootPtr);}
    // recursive inorder traversal
    void inOrder(void visit(ItemType &)) const {_inorder(visit, rootPtr);}
    // recursive postorder traversal
    void postOrder(void visit(ItemType &)) const {_postorder(visit, rootPtr);}
    
    // iterative preorder traversal
    void preOrder2(void visit(ItemType &)) const;
    // iterative inorder traversal
    void inOrder2(void visit(ItemType &)) const;
    // iterative postorder traversal
    void postOrder2(void visit(ItemType &)) const;
    
    void mirror(void visit(ItemType &, int)) const { _mirror(visit, rootPtr, -1); }
    void breadthFirst(void visit(ItemType &)) const;
    
    // abstract functions to be implemented by derived class
    virtual bool insert(const ItemType & newData, int compare(ItemType, ItemType)) = 0;
    //virtual bool insertByKey2(const ItemType & newData, int compare(ItemType, ItemType)) = 0;
    virtual bool removeFromT(const ItemType & data, int compare(ItemType, ItemType)) = 0;
    virtual bool removeFromT2(const ItemType & data, int compare(ItemType, ItemType), int compare2(ItemType, ItemType)) = 0;
    virtual bool getEntry(ItemType & anEntry, void visit(ItemType &), int compare(ItemType, ItemType)) const = 0;
    
    //    void writetoFile(std::string filename);
    
private:
    // delete all nodes from the tree
    void destroyTree(BinaryNode<ItemType>* nodePtr);
    
    // internal traverse
    void _preorder(void visit(ItemType &), BinaryNode<ItemType>* nodePtr) const;
    void _inorder(void visit(ItemType &), BinaryNode<ItemType>* nodePtr) const;
    void _postorder(void visit(ItemType &), BinaryNode<ItemType>* nodePtr) const;
    void _mirror(void visit(ItemType &, int), BinaryNode<ItemType>* nodePtr, int) const;
    
};

//Destroy the entire tree
template<class ItemType>
void BinaryTree<ItemType>::destroyTree(BinaryNode<ItemType>* nodePtr)
{
    if (nodePtr)
    {
        destroyTree(nodePtr->getLeftPtr());
        destroyTree(nodePtr->getRightPtr());
        delete nodePtr;
    }
}

//Preorder Traversal
template<class ItemType>
void BinaryTree<ItemType>::_preorder(void visit(ItemType &), BinaryNode<ItemType>* nodePtr) const
{
    if (nodePtr != 0)
    {
        ItemType item = nodePtr->getItem();
        visit(item);
        _preorder(visit, nodePtr->getLeftPtr());
        _preorder(visit, nodePtr->getRightPtr());
    }
}

//Inorder Traversal
template<class ItemType>
void BinaryTree<ItemType>::_inorder(void visit(ItemType &), BinaryNode<ItemType>* nodePtr) const
{
    if (nodePtr)
    {
        _inorder(visit, nodePtr->getLeftPtr());
        ItemType item = nodePtr->getItem();
        visit(item);
        _inorder(visit, nodePtr->getRightPtr());
    }
}

//Postorder Traversal
template<class ItemType>
void BinaryTree<ItemType>::_postorder(void visit(ItemType &), BinaryNode<ItemType>* nodePtr) const
{
    if (nodePtr)
    {
        _postorder(visit, nodePtr->getLeftPtr());
        _postorder(visit, nodePtr->getRightPtr());
        ItemType item = nodePtr->getItem();
        visit(item);
    }
}

template<class ItemType>
void BinaryTree<ItemType>::_mirror(void visit(ItemType &, int), BinaryNode<ItemType>* nodePtr, int level) const
{
    if (nodePtr)
    {
        level++;
        ItemType item = nodePtr->getItem();
        visit(item, level);
        _mirror(visit, nodePtr->getRightPtr(), level);
        _mirror(visit, nodePtr->getLeftPtr(), level);
        level--;
    }
}


template<class ItemType>
void BinaryTree<ItemType>::breadthFirst(void visit(ItemType &)) const
{
    if (!rootPtr)
        return;
    Queue<BinaryNode<ItemType>*> queue;
    queue.enqueue(rootPtr);
    BinaryNode<ItemType>* currPtr;
    while (!queue.isEmpty())
    {
        queue.dequeue(currPtr);
        ItemType item = currPtr->getItem();
        visit(item);
        if (currPtr->getLeftPtr())
            queue.enqueue(currPtr->getLeftPtr());
        if (currPtr->getRightPtr())
            queue.enqueue(currPtr->getRightPtr());
    }
    cout << endl;
}

template <class ItemType>
void BinaryTree<ItemType>::preOrder2(void visit(ItemType &)) const
{
    if (!rootPtr)
        return;
    Stack<BinaryNode<ItemType>*> stack;
    stack.push(rootPtr);
    BinaryNode<ItemType>* currPtr;
    while (!stack.isEmpty())
    {
        stack.pop(currPtr);
        ItemType item = currPtr->getItem();
        visit(item);
        //visit(currPtr->getItem());
        if (currPtr->getRightPtr())
            stack.push(currPtr->getRightPtr());
        if (currPtr->getLeftPtr())
            stack.push(currPtr->getLeftPtr());
    }
}

template <class ItemType>
void BinaryTree<ItemType>::inOrder2(void visit(ItemType &)) const
{
    if (!rootPtr)
        return;
    Stack<BinaryNode<ItemType>*> stack;
    BinaryNode<ItemType>* currPtr = rootPtr;
    stack.push(currPtr);
    while (!stack.isEmpty())
    {
        while (currPtr->getLeftPtr())
        {
            stack.push(currPtr->getLeftPtr());
            currPtr = currPtr->getLeftPtr();
        }
        stack.pop(currPtr);
        ItemType item = currPtr->getItem();
        visit(item);
        while (!currPtr->getRightPtr() && !stack.isEmpty())
        {
            stack.pop(currPtr);
            item = currPtr->getItem();
            visit(item);
        }
        if (currPtr->getRightPtr())
        {
            currPtr = currPtr->getRightPtr();
            stack.push(currPtr);
        }
    }
}

template <class ItemType>
void BinaryTree<ItemType>::postOrder2(void visit(ItemType &)) const
{
    if (!rootPtr)
        return;
    Stack<BinaryNode<ItemType>*> s1, s2;
    BinaryNode<ItemType>* currPtr = rootPtr;
    ItemType item;
    s1.push(currPtr);
    while (!s1.isEmpty())
    {
        s1.pop(currPtr);
        s2.push(currPtr);
        if (currPtr->getLeftPtr())
            s1.push(currPtr->getLeftPtr());
        if (currPtr->getRightPtr())
            s1.push(currPtr->getRightPtr());
    }
    while(!s2.isEmpty())
    {
        s2.pop(currPtr);
        item = currPtr->getItem();
        visit(item);
    }
}
//template <class ItemType>
//void BinaryTree<ItemType>::writetoFile(string filename)
//{
//    {
//        ofstream outfile;
//        outfile.open(filename);
//        if(nodePtr){
//            _inorder(visit, nodePtr->getLeftPtr());
//            ItemType item = nodePtr->getItem();
//            outfile << item << endl;
//            _inorder(visit, nodePtr->getRightPtr());
//        }
//        outfile.close();
//    }
//}
#endif

