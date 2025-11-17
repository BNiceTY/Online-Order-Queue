// Program: Online Order Queue 1.0
// Author: Bruce Nebergall
// Last updated: 2025-11-16
// Purpose: Simulate an online order shipping queue using a linked queue; allow adding, viewing, shipping, and searching orders by ID.

#include <iostream>
#include <string>
#include <limits>
#include "linkedQueueType.h"

using namespace std;

// struct to represent an online order to be shipped
struct Order
{
    int    id;            // internal queue ID
    string customerName;
    string orderNumber;   // external order number
    string shippingMethod;

    bool operator==(const Order& other) const
    {
        // For list/queue comparisons, orders are equal if their IDs match
        return id == other.id;
    }

    bool operator!=(const Order& other) const
    {
        return !(*this == other);
    }
};

void printOrder(const Order& o)
{
    cout << "Order #" << o.id
         << " | Customer: " << o.customerName
         << " | Order Number: " << o.orderNumber
         << " | Shipping: " << o.shippingMethod << '\n';
}

// Helper: search for an order by ID, return its positio, and copies the found order into foundOrder
// Returns -1 if not found.
int findOrderById(linkedQueueType<Order> queueCopy, int id, Order& foundOrder)
{
    int position = 1;

    while (!queueCopy.isEmptyQueue())
    {
        Order current = queueCopy.front();
        if (current.id == id)
        {
            foundOrder = current;
            return position;
        }

        queueCopy.deleteQueue();
        ++position;
    }

    return -1;  
}

int main()
{

    cout << "=====================================\n";
    cout << "  Welcome to the Online Order Queue  \n";
    cout << "=====================================\n";
    cout << "This program simulates online orders waiting\n"
         << "to be shipped using a linked queue.\n\n";

    linkedQueueType<Order> orderQueue;   // our queue of orders
    int nextOrderId = 1;                 // auto-incrementing internal ID

    int choice = 0;

    while (true)
    {
        cout << "\n==== Online Order Queue Menu ====\n"
             << "1. Add new order\n"
             << "2. Ship next order\n"
             << "3. View next order to ship (front)\n"
             << "4. View most recently added order (back)\n"
             << "5. Search for order by ID\n"
             << "6. Exit\n"
             << "Enter choice: ";

        cin >> choice;

        if (!cin)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1)
        {
            // Add new order
            Order o;
            o.id = nextOrderId++;

            cout << "Enter customer name: ";
            getline(cin, o.customerName);

            cout << "Enter order number: ";
            getline(cin, o.orderNumber);

            cout << "Enter shipping method (e.g., Standard, Expedited): ";
            getline(cin, o.shippingMethod);

            orderQueue.addQueue(o);
            cout << "\nOrder added to queue:\n";
            printOrder(o);
        }
        else if (choice == 2)
        {
            // Ship next order (remove from queue)
            if (orderQueue.isEmptyQueue())
            {
                cout << "No orders to ship. The queue is empty.\n";
            }
            else
            {
                Order next = orderQueue.front();
                cout << "Shipping the following order:\n";
                printOrder(next);

                orderQueue.deleteQueue();
                cout << "Order removed from the queue.\n";
            }
        }
        else if (choice == 3)
        {
            // View front order
            if (orderQueue.isEmptyQueue())
            {
                cout << "No orders waiting. The queue is empty.\n";
            }
            else
            {
                cout << "Next order to ship (front of queue):\n";
                printOrder(orderQueue.front());
            }
        }
        else if (choice == 4)
        {
            // View back order
            if (orderQueue.isEmptyQueue())
            {
                cout << "No orders in the queue.\n";
            }
            else
            {
                cout << "Most recently added order (back of queue):\n";
                printOrder(orderQueue.back());
            }
        }
        else if (choice == 5)
        {
            // Search by order ID
            if (orderQueue.isEmptyQueue())
            {
                cout << "The queue is empty. No orders to search.\n";
            }
            else
            {
                int searchId;
                cout << "Enter the order ID to search for: ";
                cin >> searchId;

                if (!cin)
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Search cancelled.\n";
                    continue;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                Order found;
                int position = findOrderById(orderQueue, searchId, found);

                if (position == -1)
                {
                    cout << "No order with ID " << searchId
                         << " found in the queue.\n";
                }
                else
                {
                    cout << "Order found at position " << position
                         << " in the queue:\n";
                    printOrder(found);
                }
            }
        }
        else if (choice == 6)
        {
            cout << "Exiting Online Order Queue. Goodbye!\n";
            break;
        }
        else
        {
            cout << "Invalid choice. Please select 1–6.\n";
        }
    }

    return 0;
}
