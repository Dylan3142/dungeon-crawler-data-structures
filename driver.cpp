#include<iostream>
#include <vector>
#include<fstream>
#include <cstdlib>
#include <ctime>
#include <chrono>

#include "hash.hpp"
#include "PriorityQueue.hpp"
#include "enemy_graph.hpp"

using namespace std;
using namespace std::chrono;

void displayMenu()//keep it in starter code
{
    cout<<"------------------"<<endl;
    cout<<"1: Build the datastructure (call it only once)"<<endl;
    cout<<"2: Add a new item"<<endl;
    cout<<"3: Peek most powerful item from character"<<endl;
    cout<<"4: Pop most powerful item from character"<<endl;
    cout<<"5: Print all items for character"<<endl;
    cout<<"6: Get number of collisions"<<endl;
    cout<<"7: Print the table"<<endl;
	cout<<"8: Find easiest route through dungeon"<<endl;
    cout<<"9: Exit"<<endl;
    cout<<"------------------"<<endl;

}

int main(int argc, char* argv[])
{
    if (argc <3)
    {
        cout<<"need correct num of arg"<<endl;
    }
    string fname =argv[1];
    int tableSize = stoi(argv[2]);
    
    int ch = 0;
    string chs;
    HashTable ht(5);
    bool built = false;
    while(ch!=9)
    {
        displayMenu();
        cout<<"Give your choice >> ";
        getline(cin, chs);
        ch =stoi(chs);
        switch (ch)
        {
            case 1:{ // bulk build (should only build on first call)
				if(built)
                {
                    cout << "only call once" << endl;
                    break; 
                }
                ht.buildBulk(fname);
                built = true;
                break;
            }
            case 2:{ // Insert new items from console
				string charName;
                string itemName;
                string Sdamage;
                string comment;
                int damage; 

                cout << "Character Name: ";
                getline(cin, charName);

                cout << "Item Name: ";
                getline(cin, itemName);

                cout << "Damage: ";
                getline(cin, Sdamage);
                damage = stoi(Sdamage);

                cout << "Comment: "; 
                getline(cin, comment);

                ItemInfo newItem;
                newItem.characterName = charName;
                newItem.itemName = itemName;
                newItem.comment = comment;
                newItem.damage = damage; 

                ht.insertItem(newItem);
                break;
            }
            case 3:{ // Peek 
                string charName; 
				cout << "Character Name: ";
                getline(cin, charName);

                node* item = ht.searchCharacter(charName);
                if(!item)
                {
                    cout << "no record found." << endl; 
                    break;
                }
                else
                {
                    cout << "retrieved result" << endl;
                }
                
                cout << "Character Name: " << charName << endl; 
                cout << "Item: " << item->pq.peek()->itemName << endl;
                cout << "Damage: " << item->pq.peek()->damage << endl;
                cout << "Comment: " << item->pq.peek()->comment << endl;
                break;
			}
            case 4:{ // Pop
                string charName;
				cout << "Character Name: ";
                getline(cin, charName);
                node* item = ht.searchCharacter(charName);

                if(!item)
                {
                    cout << "no record found." << endl;
                    break;
                }
                item->pq.pop();
                
                if(item->pq.isEmpty())
                {
                    cout << "PQ Emptied..." << endl;
                }
                break;
            }
            case 5:{ // Print all items for character
				string charName;
                cout << "Character Name: ";
                getline(cin, charName);

                node* item = ht.searchCharacter(charName);

                if(!item)
                {
                    cout << "no record found.";
                    break;
                }

                if(item->pq.isEmpty())
                {
                    cout << "pq empty" << endl;
                }
                else
                {
                    item->pq.print();
                }
                break;
			}
            case 6: { // Display collisions
				cout << "Number of Collision: " << ht.getNumCollision() << endl;
                break;
			}
            case 7: { // Print table
				ht.printTable();
                break;
			}
			case 8:{ // Find easiest path through dungeon
				cout << "Input dungeon(file name): " << endl;
				string dungeonFile;
				getline(cin, dungeonFile);
				EnemyGraph G;
				G.buildGraphFromFile(dungeonFile);
				cout << G.findEasiestPath(ht) << endl;
				break;
			}
			case 9:
				cout << "Goodbye..." << endl;
				break;
       
            default:
                cout<<"Give a valid entry"<<endl;
                break;
        }
    }
}
