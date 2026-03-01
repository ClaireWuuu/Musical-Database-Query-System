// Binary Search Tree ADT
// Created by A. Student
// Modified by: Ge Peng

#ifndef _BINARY_SEARCH_TREE
#define _BINARY_SEARCH_TREE

#include "BinaryTree.h"

template<class ItemType>
class BinarySearchTree : public BinaryTree<ItemType>
{
private:
    // internal insert node: insert newNode in nodePtr subtree
    BinaryNode<ItemType>* _insert(BinaryNode<ItemType>* nodePtr, BinaryNode<ItemType>* newNode, int compare(ItemType, ItemType));
    
    // internal remove node: locate and delete target node under nodePtr subtree
    BinaryNode<ItemType>* _removeFromT(BinaryNode<ItemType>* nodePtr, const ItemType target, bool & success, int compare(ItemType, ItemType));
    BinaryNode<ItemType>* _removeFromT2(BinaryNode<ItemType>* nodePtr,  ItemType target, bool & success, int compare(ItemType, ItemType), int compare2(ItemType, ItemType));
    // delete target node from tree, called by internal remove node
    BinaryNode<ItemType>* deleteNode(BinaryNode<ItemType>* targetNodePtr);
    
    // remove the leftmost node in the left subtree of nodePtr
    BinaryNode<ItemType>* removeLeftmostNode(BinaryNode<ItemType>* nodePtr, ItemType & successor);
    
    // search for target node
    BinaryNode<ItemType>* findNode(BinaryNode<ItemType>* treePtr, ItemType & target, int compare(ItemType, ItemType)) const;
    
    // get smallest node
    BinaryNode<ItemType>* _getSmallest(BinaryNode<ItemType>* nodePtr) const;
    
    // get largest node
    BinaryNode<ItemType>* _getLargest(BinaryNode<ItemType>* nodePtr) const;
    
    
public:
    // insert a node at the correct location
    bool insert(const ItemType & newEntry, int compare(ItemType, ItemType));
    // remove a node if found
    bool removeFromT(const ItemType & anEntry, int compare(ItemType, ItemType));
    bool removeFromT2(const ItemType & anEntry, int compare(ItemType, ItemType), int compare2(ItemType, ItemType));
    // find a target node
    bool getEntry(ItemType & target, void visit(ItemType &), int compare(ItemType, ItemType)) const;
    bool getSmallest(ItemType &smallest) const;
    bool getLargest(ItemType &largest) const;
    bool deleteRoot(ItemType & dataOut);
};


///////////////////////// public function definitions ///////////////////////////
//Inserting items by key within a tree
template<class ItemType>
bool BinarySearchTree<ItemType>::insert(const ItemType & newEntry, int compare(ItemType, ItemType))
{
    BinaryNode<ItemType>* newNodePtr = new BinaryNode<ItemType>(newEntry);
    this->rootPtr = _insert(this->rootPtr, newNodePtr, compare);
    this->count++;
    return true;
}


//Removing items within a tree
template<class ItemType>
bool BinarySearchTree<ItemType>::removeFromT(const ItemType & anEntry, int compare(ItemType, ItemType))
{
    bool isSuccessful = false;
    this->rootPtr = _removeFromT(this->rootPtr, anEntry, isSuccessful, compare);
    if (isSuccessful)
        this->count--;
    return isSuccessful;
}

template<class ItemType>
bool BinarySearchTree<ItemType>::removeFromT2(const ItemType & anEntry, int compare(ItemType, ItemType), int compare2(ItemType, ItemType))
{
    bool isSuccessful = false;
    this->rootPtr = _removeFromT2(this->rootPtr, anEntry, isSuccessful, compare, compare2);
    if (isSuccessful)
        this->count--;
    return isSuccessful;
}



template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::_removeFromT2(BinaryNode<ItemType>* nodePtr,  ItemType target, bool & success, int compare(ItemType, ItemType), int compare2(ItemType, ItemType))
{
    if (nodePtr == 0)
    {
        success = false;
        return 0;
    }
    if (compare(target, nodePtr->getItem()) == 1)
        
        nodePtr->setLeftPtr(_removeFromT2(nodePtr->getLeftPtr(), target, success, compare, compare2));
    
    else if (compare(target, nodePtr->getItem()) == -1)
        
        nodePtr->setRightPtr(_removeFromT2(nodePtr->getRightPtr(), target, success, compare, compare2));
    
    else
    {
        //cout << "Found same title item\n";
        if (compare2(target, nodePtr->getItem()) == 0)
        {
            //cout << "Found same key and same title item\n";
            nodePtr = deleteNode(nodePtr);
            success = true;
        }
        else
            nodePtr->setRightPtr(_removeFromT2(nodePtr->getRightPtr(), target, success, compare, compare2));
    }
    return nodePtr;
    
    
}


//Finding entries within a tree
template<class ItemType>
bool BinarySearchTree<ItemType>::getEntry(ItemType & anEntry, void visit(ItemType &), int compare(ItemType, ItemType)) const
{
    
    ItemType returnedItem;
    bool found = false;
    
    BinaryNode<ItemType>* returnedNode = findNode(this->rootPtr, anEntry, compare);
    while (returnedNode)
    {
        returnedItem = returnedNode->getItem();
        visit(returnedItem);
        
        returnedNode = findNode(returnedNode->getRightPtr(), anEntry, compare);
        found = true;
    }
    return found;
}

template<class ItemType>
bool BinarySearchTree<ItemType>::getSmallest(ItemType &smallest) const
{
    bool found = false;
    BinaryNode<ItemType>* smallestPtr;
    smallestPtr = _getSmallest(this->rootPtr);
    if (smallestPtr)
    {
        smallest = smallestPtr->getItem();
        found = true;
    }
    return found;
}

template<class ItemType>
bool BinarySearchTree<ItemType>::getLargest(ItemType &largest) const
{
    bool found = false;
    BinaryNode<ItemType>* largestPtr;
    largestPtr = _getLargest(this->rootPtr);
    if (largestPtr)
    {
        largest = largestPtr->getItem();
        found = true;
    }
    return found;
}


//////////////////////////// private functions ////////////////////////////////////////////
//Implementation of the insert operation
template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::_insert(BinaryNode<ItemType>* nodePtr,
                                                          BinaryNode<ItemType>* newNodePtr,
                                                          int compare(ItemType, ItemType))
{
    if (!nodePtr)
        nodePtr = newNodePtr;
    else
    {
        if (compare(newNodePtr->getItem(), nodePtr->getItem()) == 1)
            nodePtr->setLeftPtr(_insert(nodePtr->getLeftPtr(), newNodePtr, compare));
        else
            nodePtr->setRightPtr(_insert(nodePtr->getRightPtr(), newNodePtr, compare));
    }
    return nodePtr;
}


//Implementation of the remove operation
template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::_removeFromT(BinaryNode<ItemType>* nodePtr,
                                                               const ItemType target,
                                                               bool & success, int compare(ItemType, ItemType))
{
    if (nodePtr == 0)
    {
        success = false;
        return 0;
    }
    if (compare(target, nodePtr->getItem()) == 1)
        nodePtr->setLeftPtr(_removeFromT(nodePtr->getLeftPtr(), target, success, compare));
    else if (compare(target, nodePtr->getItem()) == -1)
        nodePtr->setRightPtr(_removeFromT(nodePtr->getRightPtr(), target, success, compare));
    else
    {
        nodePtr = deleteNode(nodePtr);
        success = true;
    }
    return nodePtr;
}

//Implementation of the delete operation
template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::deleteNode(BinaryNode<ItemType>* nodePtr)
{
    if (nodePtr->isLeaf())
    {
        delete nodePtr;
        nodePtr = 0;
        return nodePtr;
    }
    else if (nodePtr->getLeftPtr() == 0)
    {
        BinaryNode<ItemType>* nodeToConnectPtr = nodePtr->getRightPtr();
        delete nodePtr;
        nodePtr = 0;
        return nodeToConnectPtr;
    }
    else if (nodePtr->getRightPtr() == 0)
    {
        BinaryNode<ItemType>* nodeToConnectPtr = nodePtr->getLeftPtr();
        delete nodePtr;
        nodePtr = 0;
        return nodeToConnectPtr;
    }
    else
    {
        ItemType newNodeValue;
        nodePtr->setRightPtr(removeLeftmostNode(nodePtr->getRightPtr(), newNodeValue));
        nodePtr->setItem(newNodeValue);
        return nodePtr;
    }
}
//Implementation to remove the left leaf
template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::removeLeftmostNode(BinaryNode<ItemType>* nodePtr,
                                                                     ItemType & successor)
{
    if (nodePtr->getLeftPtr() == 0)
    {
        successor = nodePtr->getItem();
        return deleteNode(nodePtr);
    }
    else
    {
        nodePtr->setLeftPtr(removeLeftmostNode(nodePtr->getLeftPtr(), successor));
        return nodePtr;
    }
}

//Implementation for the search operation
template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::findNode(BinaryNode<ItemType>* nodePtr,
                                                           ItemType & target, int compare(ItemType, ItemType)) const
{
    BinaryNode<ItemType>* found = NULL;
    while (nodePtr && !found)
    {
        if (compare(target, nodePtr->getItem()) == 1)
            nodePtr = nodePtr->getLeftPtr();
        else if (compare(target, nodePtr->getItem()) == -1)
            nodePtr = nodePtr->getRightPtr();
        else
            found = nodePtr;
    }
    return found;
}

template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::_getSmallest(BinaryNode<ItemType>* nodePtr) const
{
    
    if (!nodePtr->getLeftPtr())
        return nodePtr;
    return _getSmallest(nodePtr->getLeftPtr());
}

template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::_getLargest(BinaryNode<ItemType>* nodePtr) const
{
    if (!nodePtr->getRightPtr())
        return nodePtr;
    return _getLargest(nodePtr->getRightPtr());
}

template<class ItemType>
bool BinarySearchTree<ItemType>::deleteRoot(ItemType &dataOut)
{
    //root with two child
    if (this->rootPtr && this->rootPtr->getRightPtr() && this->rootPtr->getLeftPtr())
    {
        dataOut = deleteNode(this->rootPtr)->getItem();
        return true;
    }
    return false;
}


#endif
