#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAITLIST 100
#define MAX_UNDO 100
#define INT_MAX 100
#define MAX_STATIONS 3

//Passenger
struct Passenger {
    char name[50];
    int age;
    int seat_no;
    struct Passenger* next;
};

//Waitlist
struct Waitlist {
    int front, rear;
    struct Passenger* passengers[MAX_WAITLIST];
};

//Train
struct Train {
    int train_no;
    char source[50];
    char destination[50];
    int total_seats;
    int available_seats;
    int seats[100]; 
    struct Passenger* passenger_list;
    struct Waitlist waitlist;
    struct Train* next;
};
struct Edge {
    int dest;
    int weight; 
    struct Edge* next;
};

//adjustancy list
struct AdjList {
    struct Edge* head;  
};


struct Graph {
    int numVertices;
    struct AdjList* adjLists;
};


// heap for displaying train based on available seats
struct MaxHeap {
    struct Train* trains[MAX_STATIONS];
    int size;
};


void swap(struct Train** a, struct Train** b) {
    struct Train* temp = *a;
    *a = *b;
    *b = temp;
}


void heapify(struct MaxHeap* heap, int index) {
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    int largest = index;
    while(1){
        if (left < heap->size && heap->trains[left]->available_seats > heap->trains[largest]->available_seats) {
        largest = left;
    }
    if (right < heap->size && heap->trains[right]->available_seats > heap->trains[largest]->available_seats) {
        largest = right;
    }
    if (largest != index) {
        swap(&heap->trains[index], &heap->trains[largest]);
        
    }
    else {
        break;
    }
    }

    
}


void insertMaxHeap(struct MaxHeap* heap, struct Train* train) {
    if (heap->size == MAX_STATIONS) {
        printf("Heap is full\n");
        return;
    }
    heap->trains[heap->size] = train;
    int index = heap->size;
    heap->size++;

    
    while (index != 0 && heap->trains[(index - 1) / 2]->available_seats < heap->trains[index]->available_seats) {
        swap(&heap->trains[index], &heap->trains[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

//removing available heap root
struct Train* removeMax(struct MaxHeap* heap) {
    if (heap->size == 0) {
        return NULL;
    }
    struct Train* root = heap->trains[0];
    heap->trains[0] = heap->trains[heap->size - 1];
    heap->size--;
    heapify(heap, 0);
    return root;
}

//
void displayMaxHeap(struct MaxHeap* heap) {
    if (heap->size == 0) {
        printf("No trains available in the heap.\n");
        return;
    }
    printf("Trains with available seats in descending order:\n");
    for (int i = 0; i < heap->size; i++) {
        printf("Train No: %d, Source: %s, Destination: %s, Available Seats: %d\n",
               heap->trains[i]->train_no, heap->trains[i]->source, heap->trains[i]->destination,
               heap->trains[i]->available_seats);
    }
}


struct Edge* createEdge(int dest, int weight) {
    struct Edge* newEdge = (struct Edge*)malloc(sizeof(struct Edge));
    newEdge->dest = dest;
    newEdge->weight = weight;
    newEdge->next = NULL;
    return newEdge;
}

struct Graph* createGraph(int numVertices) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->numVertices = numVertices;
    graph->adjLists = (struct AdjList*)malloc(numVertices * sizeof(struct AdjList));

    for (int i = 0; i < numVertices; i++)
        graph->adjLists[i].head = NULL;

    return graph;
}

// route to graph
void addRoute(struct Graph* graph, int src, int dest, int weight) {
    struct Edge* newEdge = createEdge(dest, weight);
    newEdge->next = graph->adjLists[src].head;
    graph->adjLists[src].head = newEdge;
}


void displayGraph(struct Graph* graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        struct Edge* temp = graph->adjLists[i].head;
        printf("Station %d routes:\n", i);
        while (temp) {
            printf(" -> Station %d (Weight: %d)\n", temp->dest, temp->weight);
            temp = temp->next;
        }
        printf("\n");
    }
}

//dijkstra
void dijkstra(struct Graph* graph, int src) {
    int dist[MAX_STATIONS];
    int visited[MAX_STATIONS] = {0};

    for (int i = 0; i < graph->numVertices; i++)
        dist[i] = INT_MAX;
    dist[src] = 0;

    for (int i = 0; i < graph->numVertices - 1; i++) {
        int minDist = INT_MAX, minIndex;
        for (int v = 0; v < graph->numVertices; v++)
            if (!visited[v] && dist[v] <= minDist)
                minDist = dist[v], minIndex = v;

        visited[minIndex] = 1;

        struct Edge* edge = graph->adjLists[minIndex].head;
        while (edge != NULL) {
            if (!visited[edge->dest] && dist[minIndex] != INT_MAX && dist[minIndex] + edge->weight < dist[edge->dest])
                dist[edge->dest] = dist[minIndex] + edge->weight;
            edge = edge->next;
        }
    }

    printf("Shortest paths from station %d:\n", src);
    for (int i = 0; i < graph->numVertices; i++)
        printf("To station %d: %d\n", i, dist[i]);
}

// waitlist queue
void initializeQueue(struct Waitlist* queue) {
    queue->front = -1;
    queue->rear = -1;
}

int isQueueEmpty(struct Waitlist* queue) {
    return queue->front == -1;
}

void enqueue(struct Waitlist* queue, struct Passenger* passenger) {
    if (queue->rear == MAX_WAITLIST - 1) {
        printf("Waitlist is full.\n");
        return;
    }
    if (queue->front == -1) queue->front = 0;
    queue->passengers[++queue->rear] = passenger;
}

struct Passenger* dequeue(struct Waitlist* queue) {
    if (isQueueEmpty(queue)) return NULL;
    struct Passenger* passenger = queue->passengers[queue->front];
    if (queue->front == queue->rear) queue->front = queue->rear = -1;
    else queue->front++;
    return passenger;
}


struct Train* addTrain(struct Train* head, int train_no, char* source, char* destination, int total_seats) {
    struct Train* new_train = (struct Train*)malloc(sizeof(struct Train));
    new_train->train_no = train_no;
    strcpy(new_train->source, source);
    strcpy(new_train->destination, destination);
    new_train->total_seats = total_seats;
    new_train->available_seats = total_seats;
    new_train->passenger_list = NULL;
    initializeQueue(&new_train->waitlist);
    for (int i = 0; i < total_seats; i++) new_train->seats[i] = 0;
    new_train->next = head;
    return new_train;
}

//search train by number
struct Train* searchTrain(struct Train* head, int train_no) {
    struct Train* current = head;
    while (current != NULL) {
        if (current->train_no == train_no) return current;
        current = current->next;
    }
    return NULL;
}

//booking seat
void bookSeatOnTrain(struct Train* head,struct MaxHeap* heap) {
    int train_no;
    struct Passenger* new_passenger = (struct Passenger*)malloc(sizeof(struct Passenger));

    printf("Enter train number: ");
    scanf("%d", &train_no);
    

    struct Train* selected_train = searchTrain(head, train_no);
    
    if (selected_train == NULL) {
        printf("Train not found.\n");
        free(new_passenger);
        return;
    }
    
    
    
    printf("Enter passenger name: ");
    scanf("%s", new_passenger->name);
    printf("Enter passenger age: ");
    scanf("%d", &new_passenger->age);
    
   
    if (selected_train->available_seats > 0) {
        for (int i = 0; i < heap->size; i++) {
        if (heap->trains[i] == selected_train) {
            heap->trains[i] = heap->trains[heap->size - 1]; 
            heap->size--;
            heapify(heap, i);
            break;
        }
    }
        for (int i = 0; i < selected_train->total_seats; i++) {
            if (selected_train->seats[i] == 0) { 
                selected_train->seats[i] = 1;    //1 for booked
                new_passenger->seat_no = i + 1;
                selected_train->available_seats--;
                new_passenger->next = selected_train->passenger_list;
                selected_train->passenger_list = new_passenger;
                printf("Seat booked in train %d: Seat number %d\n", train_no, new_passenger->seat_no);
                 insertMaxHeap(heap, selected_train);
                return;
            }
        }
    } else {
        printf("No available seats. Adding to waitlist.\n");
        enqueue(&selected_train->waitlist, new_passenger);
        insertMaxHeap(heap, selected_train);
    }
}

// display passengers 
void displayPassengers(struct Train* train) {
    struct Passenger* current = train->passenger_list;
    if (current == NULL) {
        printf("No passengers in train %d.\n", train->train_no);
        return;
    }
    printf("Passengers in train %d:\n", train->train_no);
    while (current != NULL) {
        printf("Name: %s, Age: %d, Seat No: %d\n", current->name, current->age, current->seat_no);
        current = current->next;
    }
}

void cancelBooking(struct Train* train, struct MaxHeap* heap, int seat_no) {
    struct Passenger *prev = NULL, *current = train->passenger_list;

    
    while (current != NULL && current->seat_no != seat_no) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Booking not found for seat number %d.\n", seat_no);
        return;
    }

    
    for (int i = 0; i < heap->size; i++) {
        if (heap->trains[i] == train) {
            heap->trains[i] = heap->trains[heap->size - 1]; 
            heap->size--;
            heapify(heap, i);
            break;
        }
    }

    
    if (prev == NULL) {
        train->passenger_list = current->next;
    } else {
        prev->next = current->next;
    }

  
    train->seats[seat_no - 1] = 0;//0 for not booked
    train->available_seats++;
    printf("Booking cancelled for seat number %d.\n", seat_no);

    
    free(current);

    
    if (!isQueueEmpty(&train->waitlist)) {
        struct Passenger* waitlisted_passenger = dequeue(&train->waitlist);

     
        for (int i = 0; i < train->total_seats; i++) {
            if (train->seats[i] == 0) {
                train->seats[i] = 1; 
                waitlisted_passenger->seat_no = i + 1;
                train->available_seats--;

                
                waitlisted_passenger->next = train->passenger_list;
                train->passenger_list = waitlisted_passenger;

                printf("Waitlisted passenger '%s' assigned seat number %d.\n", waitlisted_passenger->name, waitlisted_passenger->seat_no);
                
                insertMaxHeap(heap, train);
                return;
            }
        }
    }

   
    insertMaxHeap(heap, train);
}



void displayWaitlist(struct Train* train) {
    if (isQueueEmpty(&train->waitlist)) {
        printf("Waitlist is empty for train %d.\n", train->train_no);
        return;
    }
    printf("Waitlisted passengers for train %d:\n", train->train_no);
    for (int i = train->waitlist.front; i <= train->waitlist.rear; i++) {
        printf("Name: %s, Age: %d\n", train->waitlist.passengers[i]->name, train->waitlist.passengers[i]->age);
    }
}


void displayTrains(struct Train* head) {
    if (head == NULL) {
        printf("No trains available.\n");
        return;
    }
    struct Train* current = head;
    printf("Available Trains:\n");
    while (current != NULL) {
        printf("Train No: %d, Source: %s, Destination: %s, Available Seats: %d\n",
               current->train_no, current->source, current->destination, current->available_seats);
        current = current->next;
    }
}


int main() {
    struct Train* train_list = NULL;
    struct MaxHeap heap;
    heap.size = 0;

   //add default trains
    train_list = addTrain(train_list, 101, "CityA", "CityB", 5);
    train_list = addTrain(train_list, 102, "CityB", "CityC", 5);

    
    insertMaxHeap(&heap, train_list);
    insertMaxHeap(&heap, train_list->next); 

    int numStations = 3;//no of station
    struct Graph* graph = createGraph(numStations); 

    int choice;
    do {
        printf("\n1. Book a seat\n2. Display passengers\n3. Cancel a booking\n4. Display waitlist\n5. Display all trains\n6. Add a new train\n7. Add a route\n8. Display routes\n9. Find shortest path\n10. View Trains by Available Seats (Max-Heap)\n11. Exit");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookSeatOnTrain(train_list,&heap);
                break;
            case 2: {
                int train_no;
                printf("Enter train number to display passengers: ");
                scanf("%d", &train_no);
                struct Train* train = searchTrain(train_list, train_no);
                if (train) displayPassengers(train);
                else printf("Train not found.\n");
                break;
            }
            case 3: {
                int train_no, seat_no;
                printf("Enter train number: ");
                scanf("%d", &train_no);
                printf("Enter seat number to cancel: ");
                scanf("%d", &seat_no);
                struct Train* train = searchTrain(train_list, train_no);
                if (train) cancelBooking(train,&heap, seat_no);
                else printf("Train not found.\n");
                break;
            }
            case 4: {
                int train_no;
                printf("Enter train number to display waitlist: ");
                scanf("%d", &train_no);
                struct Train* train = searchTrain(train_list, train_no);
                if (train) displayWaitlist(train);
                else printf("Train not found.\n");
                break;
            }
            case 5:
                displayTrains(train_list);
                break;
            case 6: {
                int train_no, total_seats;
                char source[50], destination[50];
                printf("Enter new train number: ");
                scanf("%d", &train_no);
                printf("Enter source: ");
                scanf("%s", source);
                printf("Enter destination: ");
                scanf("%s", destination);
                printf("Enter total seats: ");
                scanf("%d", &total_seats);
                train_list = addTrain(train_list, train_no, source, destination, total_seats);
                insertMaxHeap(&heap, train_list);
                printf("Train added successfully.\n");
                break;
            }
            case 7:{
                int src, dest, weight;
                printf("Enter source station, destination station, and weight (distance/time): ");
                scanf("%d %d %d", &src, &dest, &weight);
                addRoute(graph, src, dest, weight);
                printf("Route added from station %d to %d with weight %d.\n", src, dest, weight);
                break;
            }
            case 8:
                displayGraph(graph);
                break;
            case 9:{
                int src;
                printf("Enter source station for shortest path calculation: ");
                scanf("%d", &src);
                dijkstra(graph, src);
                break;
            }
            case 10:
                displayMaxHeap(&heap);
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 11);

    return 0;
}