/*
 Kevin Ionescu
 Ivan Segoviano
 Shahsar Shamim
 Muhammad Jafri
 CMPR 131 - FALL 2026
 November 29 2026
 
 Group Project #2 - Decision Tree Manager
 
 Collaboration:
 Class design plan, function headers by Ivan Segoviano
 Function logic by Kevin Ionescu
 Big Five, destroy, and copyHelper by Muhammad Jafri
 Testing and creating driver/main by Shahsar Shamim
 
 Resources/AI Tools used: Gemini for help with the session/navigation loop and menus, claude help with bug fixes in copyHelper, claude help with making some of the comments more clear and readable,
*/

#include "DecisionTree.h"
#include <algorithm> // Used for std::max in the heightHelper function
#include <iostream>

// ===================== Big Five =====================

DecisionTree::DecisionTree() : root(nullptr) {}

DecisionTree::~DecisionTree()
{
    destroy(root);
}

DecisionTree::DecisionTree(const DecisionTree& other)
{
    root = copyHelper(other.root);
}

DecisionTree& DecisionTree::operator=(const DecisionTree& other)
{
    if (this == &other) //self assignment check
    {
        return *this;
    }
    
    Node* newRoot = copyHelper(other.root); //copy to newRoot
    destroy(root); //delete old tree
    root = newRoot; //give address to root
    return *this;
}

DecisionTree::DecisionTree(DecisionTree&& other)
{
    root = other.root; //takes ownership from other
    other.root = nullptr; //so other cant modify or delete again
}

DecisionTree& DecisionTree::operator=(DecisionTree&& other)
{
    if (this == &other) //self assignemnt check
    {
        return *this;
    }
    
    destroy(root); //destroy whats originally in where we want to copy
    root = other.root; //takes ownership from other
    other.root = nullptr; //so other cant modify or delete again
    
    return *this;
}

// ===================== Building and editing =====================

//Find function
Node* DecisionTree::find(Node* current, const std::string& text) {
    
    if (current == nullptr) {

        return nullptr;

    }

    
    if (current->text == text) {

        return current;

    }

    // Searches the "yes" subtree before the "no" subtree
    Node* foundInYes = find(current->yes, text);

    if (foundInYes != nullptr) {

        return foundInYes;

    }

    return find(current->no, text);

}

//clear the old tree, then make a new root node with this text.
void DecisionTree::setRoot(const std::string& text) {

    destroy(root);
    root = new Node(text);

}

//find the parent (find()), check that branch is empty, add a new node.
bool DecisionTree::addQuestion(const std::string& parentText, bool isYesBranch,
                               const std::string& question)
{
    
    Node* parent = find(root, parentText);

    if (parent == nullptr) {

        std::cout << "\nThere is no parent node. 0 nodes added.\n";
        return false;

    }

    if (isYesBranch == true) {

        if (parent->yes != nullptr) {
            
            std::cout << "\nThis branch has a \"yes\" node. 0 nodes added.\n";
            return false;

        }

        else {

            parent->yes = new Node(question);

        }

    }

    else {


        if (parent->no != nullptr) {

            std::cout <<"\nThis branch has a \"no\" node. 0 nodes added.\n";
            return false;

        }

        else {

            parent->no = new Node(question);

        }

    }

    return true;

}

//same steps as addQuestion.
bool DecisionTree::addLeaf(const std::string& parentText, bool isYesBranch,
                           const std::string& outcome)
{
    
    Node* parent = find(root, parentText);

    if (parent == nullptr) {

        std::cout << "\nThere is no parent node. 0 nodes added.\n";
        return false;

    }

    if (isYesBranch == true) {

        if (parent->yes != nullptr) {

            std::cout << "\nThis branch has a \"yes\" node. 0 nodes added.\n";
            return false;

        }

        else {

            parent->yes = new Node(outcome);

        }

    }

    else {


        if (parent->no != nullptr) {

            std::cout << "\nThis branch has a \"no\" node. 0 nodes added.\n";
            return false;

        }

        else {

            parent->no = new Node(outcome);

        }

    }

    return true;

}

//Find a leaf with this text, delete it, set its parent's pointer to nullptr. If the leaf is the root, delete it and set root to nullptr (empty tree).
bool DecisionTree::removeLeaf(const std::string& leafText)
{
    
    return removeLeafHelper(root, leafText);

}

//Uses a helper to pass current by reference
bool DecisionTree::removeLeafHelper(Node*& current, const std::string& leafText) {

    // Check if the parent node exists
    if (current == nullptr) {

        return false;

    }

    // Check if the node has no children and if it matches the text specified in the function call
    if (current->yes == nullptr && current->no == nullptr && current->text == leafText) {

        delete current;
        current = nullptr;

        return true;

    }

    if (removeLeafHelper(current->yes, leafText) == true) {

        return true;

    }

    else if (removeLeafHelper(current->no, leafText) == true) {

        return true;

    }

    return false;

}

//Find the node with oldText and change its text.
bool DecisionTree::rename(const std::string& oldText, const std::string& newText)
{
    // Set a target
    Node* target = find(root, oldText);

    // Check if it exists
    if (target == nullptr) {

        std::cout << "There is no node here.\n";
        return false;

    }

    // Set the old text to the new desired text
    else {

        target->text = newText;
        return true;

    }

}

//finds the node and set its attribute.
bool DecisionTree::setAttribute(const std::string& nodeText,
                                const std::string& attribute)
{
    // Set a target
    Node* target = find(root, nodeText);

    // Check if it exists
    if (target == nullptr) {

        std::cout << "There is no node here.\n";
        return false;

    }

    // Set the old attribute to the new desired attribute
    else {

        target->attribute = attribute;
        return true;

    }

}

// ===================== Viewing and running =====================

//preorder, indented by depth (use displayHelper()).
void DecisionTree::display() const {

    if (root == nullptr) {

        std::cout << "\nThe tree is empty.\n";
        return;

    }

    displayHelper(root, 0, "");

}

void DecisionTree::displayHelper(const Node* node, int depth, const std::string& label) const {

    if (node == nullptr) {

        return;

    }

    // Indent based on current depth

    for (int i = 0; i < depth; ++i) {

        std::cout << "  ";

    }

    std::cout << label << node->text << "\n";

    displayHelper(node->yes, depth + 1, "[Yes] ");
    displayHelper(node->no, depth + 1, "[No] ");

}

//tart at root, ask y/n (validate input), follow yes/no until a leaf. If a question is missing its yes or no branch, print a message and ask again instead of crashing.
void DecisionTree::runSession() const {

    if (root == nullptr) {

        std::cout << "The decision tree is empty.\n";
        return;

    }

    const Node* current = root;
    std::string input;

    // Loop while current node is not a leaf
    while (current->yes != nullptr || current->no != nullptr) {

        std::cout << current->text << " (y/n): ";
        std::cin >> input;

        // Validate input (accepts y/Y/yes/Yes and n/N/no/No)
        if (input == "y" || input == "Y" || input == "yes" || input == "Yes") {

            if (current->yes == nullptr) {

                std::cout << "No 'yes' branch available for this question. Please try again.\n";

            }

            else {

                current = current->yes;

            }

        }

        else if (input == "n" || input == "N" || input == "no" || input == "No") {

            if (current->no == nullptr) {

                std::cout << "No 'no' branch available for this question. Please try again.\n";

            }

            else {

                current = current->no;

            }

        }

        else {

            std::cout << "Invalid input. Please enter 'y' or 'n'.\n";

        }

    }

    std::cout << "Outcome: " << current->text << "\n";

}

//returns heightHelper(root).
int DecisionTree::height() const
{
    return heightHelper(root);
}

int DecisionTree::heightHelper(const Node* node) const {

    if (node == nullptr) {

        return -1; // Standard convention: empty tree = -1, single root node = 0 ??

    }

    int yesHeight = heightHelper(node->yes);
    int noHeight = heightHelper(node->no);

    return 1 + std::max(yesHeight, noHeight);

}

//returns countLeavesHelper(root).
int DecisionTree::countLeaves() const
{
    return countLeavesHelper(root);
}

int DecisionTree::countLeavesHelper(const Node* node) const {

    int totalLeaves = 0;

    if (node == nullptr) {

        return 0;

    }

    else if (node->yes == nullptr && node->no == nullptr) {

        return 1;

    }

    else {

        totalLeaves += countLeavesHelper(node->yes);
        totalLeaves += countLeavesHelper(node->no);

        return totalLeaves;

    }

}

bool DecisionTree::isEmpty() const
{
    return root == nullptr;
}

void DecisionTree::destroy(Node *&root)
{
    if (root == nullptr) //base case
    {
        return;
    }
    destroy(root->yes); //deletes the yes subtree
    destroy(root->no); //deletes the no subtree
    delete root; //deletes root
    root = nullptr; //prevents dangling point
}

Node* DecisionTree::copyHelper(const Node *otherRoot)
{
    if (otherRoot == nullptr) //base case
    {
        return nullptr;
    }
    
    Node* newNode = new Node(otherRoot->text);
    newNode->attribute = otherRoot->attribute; //copies attributes
    newNode->yes = copyHelper(otherRoot->yes); //copies yes subtree
    newNode->no = copyHelper(otherRoot->no); //copies no subtree
    return newNode;
    
}
