// CPP program to implement hashing with chaining
#include<iostream>
#include "hash.hpp"
#include<sstream>
#include<fstream>
#include "PriorityQueue.hpp"

using namespace std;


node* HashTable::createNode(string charName, node* nextNode)
{
	node *newnode = new node;
	newnode->characterName = charName;
	newnode->next = nextNode;

	return newnode; 
}


HashTable::HashTable(int bsize)
{
	tableSize = bsize; 
	numCollision = 0; 
	table = new node*[tableSize]();
}

HashTable::~HashTable()
{
	for(int i = 0; i < tableSize; i++)
	{
		node* current = table[i];
		while (current)
		{
			node* temp = current->next;
			delete current; 
			current = temp; 
		}
	}
	delete[] table;
}


void HashTable::printTable()
{
	for(int i = 0; i < tableSize; i++)
	{
		cout << "table[" << i << "]: ";
		node* current = table[i];
		while(current)
		{	
			if(current->next == nullptr)
			{
				cout << current->characterName;
			}
			else
			{
				cout << current->characterName << ", ";
			}
			current = current->next; 
		}
		cout << endl; 
	}
}


//function to calculate hash function
unsigned int HashTable::hashFunction(string charName)
{
	int sum = 0; 
	for(char a : charName)
	{
		sum += int(a);
	}
	
	return sum % tableSize;
}



node* HashTable::searchCharacter(string charName)
{
	int key = hashFunction(charName);

	node *head = table[key];
	node *current = head; 
	while(current != nullptr)
	{
		if(current->characterName == charName)
		{
			return current;
		}
		else
		{
			current = current->next; 
		}
	}
	return nullptr;
}



//function to insert
void HashTable::insertItem(ItemInfo newItem)
{
	node* item = searchCharacter(newItem.characterName);
	int idx = hashFunction(newItem.characterName);
	if(item)
	{
		item->pq.insertElement(newItem);
	}
	else
	{
		node* newNode = createNode(newItem.characterName, table[idx]);
		table[idx] = newNode;
		newNode->pq.insertElement(newItem);

		if(newNode->next != nullptr)
		{
			numCollision++;
		}
	}
}


void HashTable::buildBulk(string fname)
{
    ifstream file(fname);

	if(file.is_open())
	{
		string line;
		while(getline(file, line))
		{
			stringstream ss(line); 
			string name, item, damageStr, commentStr;

			getline(ss, name, ';');
			getline(ss, item, ';');
			getline(ss, damageStr, ';');
			getline(ss, commentStr, ';');

			ItemInfo newItem;
			newItem.characterName = name;
			newItem.itemName = item;
			newItem.damage = stoi(damageStr);
			newItem.comment = commentStr; 

			insertItem(newItem);
		}
	}

}

void HashTable::deleteEntry(string charName, string itemName)
{
	node* entry = searchCharacter(charName);

	if(!entry)
	{
		cout << "no record found" << endl; 
		return; 
	}
	
	int idx = hashFunction(charName);
	node* prev = nullptr;
	node* current = table[idx];

	while(current && current->characterName != charName)
	{
		prev = current;
		current = current->next; 
	}

	entry->pq.deleteKey(itemName);
	if(entry->pq.isEmpty())
	{
		if(prev)
		{
			prev->next = current->next; 
		}
		else
		{
			table[idx] = current->next; 
		}
		delete current; 
	}
	
}

