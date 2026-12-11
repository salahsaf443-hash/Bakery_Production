#include <iostream>
#include <string>
using namespace std;

const int n = 100;
int stackOrder[100];
string stackBaker[100];

int top = -1;

bool isStackEmpty() {
    return (top == -1);
}

bool isStackFull() {
    return (top == n - 1);
}

int stackSize() {
    return top + 1;
}


void pushBatch(int orderNo, string baker) {
    if (isStackFull()) {
        cout << "Stack OverFlow\n";
        return;
    }
    top++;
    stackOrder[top] = orderNo;
    stackBaker[top] = baker;
}

int popBatch() {
    if (isStackEmpty()) {
        cout << "Stack UnderFlow\n";
        return -1;
    }
    return stackOrder[top--];
}

int peekBatch() {
    if (isStackEmpty()) return -1;
    return stackOrder[top];
}

void removeFromStack(int orderNo) {
    int k = 0;
    for (int i = 0; i <= top; i++) {
        if (stackOrder[i] != orderNo) {
            stackOrder[k] = stackOrder[i];
            stackBaker[k] = stackBaker[i];
            k++;
        }
    }
    top = k - 1;
}

void displaystack() {
    if (isStackEmpty()) {
        cout << "No finished batches in stack\n";
        return;
    }
    cout << "Finished Batches (Stack - LIFO):\n";
    for (int i = top; i >= 0; i--) {
        cout << "Order #" << stackOrder[i]
            << " | Baker: " << stackBaker[i] << endl;
    }
}


int queueOrder[100];
string queueRecipe[100];

int front = -1, rear = -1;

bool isQueueEmpty() {
    return (front == -1 || front > rear);
}

bool isQueueFull() {
    return rear == 99;
}

int queueSize() {
    return isQueueEmpty() ? 0 : (rear - front + 1);
}

bool inQueue(int OrderNo) {
    if (isQueueEmpty()) return false;

    for (int i = front; i <= rear; i++) {
        if (queueOrder[i] == OrderNo) return true;
    }
    return false;
}

void enqueueOrder(int orderNo, string recipeName) {
    if (isQueueFull()) {
        cout << "Queue Overflow\n";
        return;
    }

    if (front == -1) front = 0;

    rear++;
    queueOrder[rear] = orderNo;
    queueRecipe[rear] = recipeName;
}

int dequeueOrder() {
    if (isQueueEmpty()) {
        cout << "Queue Underflow\n";
        return -1;
    }

    int orderNo = queueOrder[front++];

    if (front > rear)
        front = rear = -1;

    return orderNo;
}

int frontOrder() {
    if (isQueueEmpty()) return -1;
    return queueOrder[front];
}
void removeFromqueue(int orderNo) {
    if (isQueueEmpty()) return;

    int k = front;

    for (int i = front; i <= rear; i++) {
        if (queueOrder[i] != orderNo) {
            queueOrder[k] = queueOrder[i];
            queueRecipe[k] = queueRecipe[i];
            k++;
        }
    }

    rear = k - 1;

    if (front > rear)
        front = rear = -1;
}

void displayQueue() {

    if (isQueueEmpty()) {
        cout << "Oven queue is empty\n";
        return;
    }

    cout << "Orders Awaiting Ovens (Queue - FIFO):\n";

    for (int i = front; i <= rear; i++) {
        cout << "Order #" << queueOrder[i]
            << " |Recipe: " << queueRecipe[i] << endl;
    }

}


struct RecipeNode {
    int id;
    string name;
    int bakeTime;
    RecipeNode* next;
};

RecipeNode* head = NULL;

void addRecipe(int id, string name, int bakeTime) {
    RecipeNode* n = new RecipeNode;

    n->id = id;
    n->name = name;
    n->bakeTime = bakeTime;
    n->next = NULL;

    if (head == NULL) {
        head = n;
        return;
    }

    RecipeNode* temp = head;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = n;
}
RecipeNode* searchRecipe(int id) {
    RecipeNode* temp = head;

    while (temp != NULL) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }

    return NULL;
}
void deleteRecipe(int id) {
    RecipeNode* temp = head;
    RecipeNode* prev = NULL;

    if (temp != NULL && temp->id == id) {
        head = temp->next;
        delete temp;
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return;

    prev->next = temp->next;
    delete temp;
}

int RecipeCount() {
    int c = 0;

    for (RecipeNode* t = head; t != NULL; t = t->next)
        c++;

    return c;
}

void displayRecipes() {
    if (head == NULL) {
        cout << "No recipes available \n";
        return;
    }

    cout << "Recipe Records (" << RecipeCount() << "):\n";

    for (RecipeNode* t = head; t != NULL; t = t->next) {
        cout << "ID: " << t->id
            << "  | Name: " << t->name
            << "  |Bake Time: " << t->bakeTime
            << ". mins\n";
    }
}

void sortRecipesByName() {
    if (head == NULL || head->next == NULL) {
        cout << "Nothing to sort\n";
        return;
    }

    for (RecipeNode* i = head; i != NULL; i = i->next) {
        for (RecipeNode* j = i->next; j != NULL; j = j->next) {
            if (i->name > j->name) {
                swap(i->id, j->id);
                swap(i->name, j->name);
                swap(i->bakeTime, j->bakeTime);
            }
        }
    }

    cout << "Recipes sorted by name\n";
    displayRecipes();
}

struct BSTNode {
    int orderNo;
    string recipeName;
    string status;
    BSTNode* left;
    BSTNode* right;
};

BSTNode* root = NULL;

BSTNode* insertOrderBST(BSTNode* node, int orderNo, string recipeName) {
    if (node == NULL) {
        BSTNode* n = new BSTNode;

        n->orderNo = orderNo;
        n->recipeName = recipeName;
        n->status = "Waiting";
        n->left = n->right = NULL;

        return n;
    }

    if (orderNo < node->orderNo)
        node->left = insertOrderBST(node->left, orderNo, recipeName);

    else if (orderNo > node->orderNo)
        node->right = insertOrderBST(node->right, orderNo, recipeName);

    return node;
}

BSTNode* searchOrderBST(BSTNode* node, int orderNo) {
    if (node == NULL || node->orderNo == orderNo)
        return node;

    if (orderNo < node->orderNo)
        return searchOrderBST(node->left, orderNo);

    return searchOrderBST(node->right, orderNo);
}

BSTNode* findMin(BSTNode* node) {
    while (node != NULL && node->left != NULL)
        node = node->left;

    return node;

}

BSTNode* deleteOrderBST(BSTNode* node, int orderNo) {
    if (node == NULL) return NULL;

    if (orderNo < node->orderNo)
        node->left = deleteOrderBST(node->left, orderNo);

    else if (orderNo > node->orderNo)
        node->right = deleteOrderBST(node->right, orderNo);

    else {
        if (node->left == NULL) {
            BSTNode* t = node->right;
            delete node;
            return t;
        }

        if (node->right == NULL) {
            BSTNode* t = node->left;
            delete node;
            return t;
        }
        BSTNode* t = findMin(node->right);

        node->orderNo = t->orderNo;
        node->recipeName = t->recipeName;
        node->status = t->status;

        node->right = deleteOrderBST(node->right, t->orderNo);
    }

    return node;
}

void inorder(BSTNode* node) {
    if (node == NULL) return;

    inorder(node->left);
    cout << node->orderNo << " ";
    inorder(node->right);
}
void preorder(BSTNode* node) {
    if (node == NULL) return;

    cout << node->orderNo << " ";
    preorder(node->left);
    preorder(node->right);
}

void postorder(BSTNode* node) {
    if (node == NULL) return;

    postorder(node->left);
    postorder(node->right);
    cout << node->orderNo << " ";
}

int readInt() {
    int x;

    while (!(cin >> x)) {
        cout << "Invalid input, enter a number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return x;
}

string readLine() {
    string s;
    getline(cin >> ws, s);
    return s;
}

int main() {

    addRecipe(1, "Croissant", 20);
    addRecipe(2, "sourdough Bread", 45);
    addRecipe(3, "chocolate Cake", 35);

    int choice, id, orderNo, time;
    string name, baker;

    do {
        cout << "\n---BAKERY PRODUCTION ---\n";

        cout << "1. Add Recipe\n";
        cout << "2. Delete Recipe\n";
        cout << "3. Update Recipe Bake Time\n";
        cout << "4. Display Recipes\n";
        cout << "5. Sort Recipes by Name\n";
        cout << "6. Place New Order\n";
        cout << "7. search Order by Number\n";
        cout << "8. Cancel / Delete Order\n";
        cout << "9. BST Traversals (Inorder / Preorder / Postorder)\n";
        cout << "10. Bake Next Order\n";
        cout << "11. View Oven\n";
        cout << "12. Undo Last Finished Batch\n";
        cout << "0. Exit\n";

        cout << "choice: ";
        choice = readInt();

        switch (choice) {

        case 1:
            cout << "Recipe ID: ";
            id = readInt();

            if (id <= 0 || searchRecipe(id) != NULL)
                cout << "Invalid Recipe ID\n";

            else {
                cout << "Recipe Name: ";
                name = readLine();

                cout << "Bake Time (mins): ";
                time = readInt();

                addRecipe(id, name, time);
                cout << "Recipe added\n";
            }
            break;

        case 2:
            cout << "Recipe ID to delete: ";
            id = readInt();

            if (searchRecipe(id) == NULL)
                cout << "Recipe not found\n";

            else {
                deleteRecipe(id);
                cout << "Recipe deleted\n";

            }
            break;

        case 3:
            cout << "Recipe ID to Update:";
            id = readInt();

            if (searchRecipe(id) == NULL)
                cout << "Recipe not found\n";


            else {
                cout << "New Bake Time (mins): ";
                searchRecipe(id)->bakeTime = readInt();
                cout << "Updated\n";
            }
            break;

        case 4:
            displayRecipes();
            break;


        case 5:
            sortRecipesByName();
            break;


        case 6:
            cout << "Order Number: ";
            orderNo = readInt();

            if (orderNo <= 0 || searchOrderBST(root, orderNo) != NULL)
                cout << "Invalid Order Number\n";

            else if (isQueueFull())
                cout << "Oven Queue is full\n";

            else {
                displayRecipes();

                cout << "Enter Recipe ID for this order: ";
                id = readInt();

                RecipeNode* r = searchRecipe(id);

                if (r == NULL)
                    cout << "Recipe not found\n";

                else {
                    root = insertOrderBST(root, orderNo, r->name);
                    enqueueOrder(orderNo, r->name);

                    cout << "order #" << orderNo
                        << " (" << r->name
                        << ") added successfully\n";
                }
            }
            break;

        case 7:
            cout << "order Number to search: ";
            orderNo = readInt();

            {
                BSTNode* o = searchOrderBST(root, orderNo);

                if (o != NULL)
                    cout << "Found -> Order #" << o->orderNo
                    << " | Recipe: " << o->recipeName
                    << " | status: " << o->status << endl;

                else
                    cout << "Order not found\n";

            }
            break;

        case 8:
            cout << "order Number to delete: ";
            orderNo = readInt();

            if (searchOrderBST(root, orderNo) == NULL)
                cout << "Order not found\n";

            else {
                root = deleteOrderBST(root, orderNo);

                removeFromqueue(orderNo);
                removeFromStack(orderNo);

                cout << "Order #" << orderNo
                    << "deleted from BST, Queue, and stack\n";
            }
            break;

        case 9:
            if (root == NULL)
                cout << "BST is empty\n";

            else {
                cout << "Inorder: ";
                inorder(root);
                cout << endl;

                cout << "Preorder: ";
                preorder(root);
                cout << endl;

                cout << "Postorder: ";
                postorder(root);
                cout << endl;
            }
            break;

        case 10:
            if (isQueueEmpty())
                cout << "No orders Waiting for ovens\n";

            else if (isStackFull())
                cout << "Finished Batches is full\n";

            else {
                cout << "Baking Order #" << frontOrder()
                    << " |Baker Name: ";

                baker = readLine();

                orderNo = dequeueOrder();

                BSTNode* o = searchOrderBST(root, orderNo);

                if (o != NULL)
                    o->status = "Finished";
                pushBatch(orderNo, baker);

                cout << "Order #" << orderNo
                    << "baked and pushed to stack\n";
            }
            break;

        case 11:
            displayQueue();
            cout << endl;
            displaystack();
            break;

        case 12:

            if (isStackEmpty())
                cout << "No finished batches to undo\n";

            else if (isQueueFull())
                cout << "Oven queue is full\n";

            else {
                orderNo = popBatch();

                BSTNode* o = searchOrderBST(root, orderNo);

                if (o != NULL) {
                    o->status = "Waiting";
                    enqueueOrder(orderNo, o->recipeName);

                    cout << "Undo done: Order #" << orderNo
                        << "returned to Oven Queue\n";
                }
            }
            break;

        case 0:
            cout << "Program Ended\n";
            break;

        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 0);

    return 0;
}
