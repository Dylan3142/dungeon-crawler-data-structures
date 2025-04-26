#include "PriorityQueue.hpp"
#include <limits.h>
using namespace std;

void swap(ItemInfo &a, ItemInfo &b)
{
	ItemInfo temp = a;
	a = b; 
	b = temp;
}

/*
Constructor for our maxheap implementation
*/

/*
initializer list. Gives us the option to create a differnt sized heap if needed, but if 
we dont need a differently sized heap, it automatically sets to 50
*/
PriorityQ::PriorityQ()
:PriorityQ(50) 
{};

PriorityQ::PriorityQ(int capacity)
{
	this->capacity = capacity; 
	currentSize = 0; 

	heapArr = new ItemInfo[capacity];
}

/*
Finds the parent of a node, given its index.
*/
int PriorityQ::parent(int index)
{
	return (index - 1) / 2; 
}

/*
Returns the left child of a node.
*/
int PriorityQ::leftChild(int index)
{
	return (index * 2) + 1;
}

/*
Returns the right child of a node.
*/
int PriorityQ::rightChild(int index)
{
	return (index * 2) + 2; 
}

ItemInfo* PriorityQ::peek()
{
	if(currentSize == 0)
	{
		return nullptr;
	}

	return &heapArr[0];

}

void PriorityQ::heapify(int i)
{
	int l = leftChild(i);
	int r = rightChild(i);
	int largest = i;

	if(l < currentSize && heapArr[l].damage > heapArr[largest].damage)
	{
		largest = l; 
	}
	if(r < currentSize && heapArr[r].damage > heapArr[largest].damage)
	{
		largest = r; 
	}

	if(largest != i)
	{
		swap(heapArr[i], heapArr[largest]);
		heapify(largest); 
	}	
}

void PriorityQ::insertElement(ItemInfo item)
{
	if(currentSize == capacity)
	{
		return; 
	}

	currentSize++;
	int i = currentSize - 1;
	heapArr[i] = item;

	while(i != 0 && heapArr[parent(i)].damage < heapArr[i].damage)
	{
		swap(heapArr[parent(i)], heapArr[i]);
		i = parent(i); 
	}
}

/*
Prints the elements in the heap
*/
void PriorityQ::print()
{
	for(int i = 0; i < currentSize; i++)
	{
		cout << "\t" << "Item: " << heapArr[i].itemName << endl;
		cout << "\t" << "Damage: " << heapArr[i].damage << endl;
		cout << "\t" << "Comment: " << heapArr[i].comment << endl;
		cout << "\t" << "=================" << endl;
	}
}

// Optional function, use if you need to
void PriorityQ::popHelper(int i) {
	
}

// Method to remove max element (or root) from max heap
void PriorityQ::pop()
{
	if(currentSize == 0)
	{
		return;
	}

	heapArr[0] = heapArr[currentSize - 1];

	currentSize--;

	heapify(0);
}

PriorityQ::~PriorityQ()
{
	delete[] heapArr;
}

void PriorityQ::deleteKey(string item)
{
	int idx = 0;
	for(int i = 0; i < currentSize; i++)
	{
		if(heapArr[i].itemName == item)
		{
			idx = i;
			break;
		}
	}

	if(idx == currentSize - 1)
	{
		currentSize--;
		return;
	}
	
	heapArr[idx] = heapArr[currentSize - 1];
	currentSize--;

	if(idx > 0 && heapArr[idx].damage > heapArr[parent(idx)].damage)
	{
		while(idx != 0 && heapArr[parent(idx)].damage < heapArr[idx].damage)
		{
			swap(heapArr[parent(idx)], heapArr[idx]);
			idx = parent(idx); 
		}
	}
	else
	{
		heapify(idx);
	}
}
