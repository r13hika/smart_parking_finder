#include <stdio.h>
#include <string.h>

#define MAX 20
#define INF 9999

// store location details
char name[MAX][50];
int is_parking[MAX];
int total_spots[MAX];
int avail_spots[MAX];
float rate[MAX];
int n = 0; // number of locations

// graph to store distances between locations
int graph[MAX][MAX];

// reservation details
char res_vehicle[100][20];
int res_lot[100];
int res_spot[100];
int res_hours[100];
int res_count = 0;

// setup graph with no connections
void init()
{
    int i, j;
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (i == j)
                graph[i][j] = 0;
            else
                graph[i][j] = INF;
        }
    }
}

// find location by name, return index
int find(char loc[])
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (strcmp(name[i], loc) == 0)
            return i;
    }
    return -1;
}

// add a new location
void addLocation()
{
    if (n >= MAX)
    {
        printf("Cannot add more locations!\n");
        return;
    }

    printf("Enter location name: ");
    scanf("%s", name[n]);

    if (find(name[n]) != -1)
    {
        printf("Location already exists!\n");
        n--; // undo name store
        return;
    }

    printf("Is it a parking lot? (1=yes, 0=no): ");
    scanf("%d", &is_parking[n]);

    total_spots[n] = 0;
    avail_spots[n] = 0;
    rate[n] = 0;

    if (is_parking[n] == 1)
    {
        printf("How many spots does it have? ");
        scanf("%d", &total_spots[n]);
        avail_spots[n] = total_spots[n]; // all free at start

        printf("Rate per hour: ");
        scanf("%f", &rate[n]);
    }

    printf("Location added!\n");
    n++;
}

// add road between two locations
void addRoad()
{
    char a[50], b[50];
    int dist, i, j;

    printf("Enter first location: ");
    scanf("%s", a);
    printf("Enter second location: ");
    scanf("%s", b);

    i = find(a);
    j = find(b);

    if (i == -1 || j == -1)
    {
        printf("Location not found!\n");
        return;
    }

    printf("Enter distance: ");
    scanf("%d", &dist);

    graph[i][j] = dist;
    graph[j][i] = dist; // road goes both ways
    printf("Road added!\n");
}

// dijkstra to find shortest path from src
void dijkstra(int src, int dist[], int prev[])
{
    int visited[MAX];
    int i, j, u, min;

    // set all distances to infinity first
    for (i = 0; i < n; i++)
    {
        dist[i] = INF;
        prev[i] = -1;
        visited[i] = 0;
    }
    dist[src] = 0;

    for (i = 0; i < n; i++)
    {
        // pick unvisited node with smallest distance
        u = -1;
        min = INF;
        for (j = 0; j < n; j++)
        {
            if (visited[j] == 0 && dist[j] < min)
            {
                min = dist[j];
                u = j;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        // update distances of neighbours
        for (j = 0; j < n; j++)
        {
            if (visited[j] == 0 && graph[u][j] != INF)
            {
                if (dist[u] + graph[u][j] < dist[j])
                {
                    dist[j] = dist[u] + graph[u][j];
                    prev[j] = u;
                }
            }
        }
    }
}

// find nearest available parking from current location
void findParking()
{
    char start[50];
    int src, i;
    int dist[MAX], prev[MAX];
    int best, bestDist;

    printf("Enter your current location: ");
    scanf("%s", start);

    src = find(start);
    if (src == -1)
    {
        printf("Location not found!\n");
        return;
    }

    dijkstra(src, dist, prev);

    // find parking lot with smallest distance
    best = -1;
    bestDist = INF;
    for (i = 0; i < n; i++)
    {
        if (is_parking[i] == 1 && avail_spots[i] > 0 && dist[i] < bestDist)
        {
            bestDist = dist[i];
            best = i;
        }
    }

    if (best == -1)
    {
        printf("No parking available!\n");
        return;
    }

    // print path by tracing back using prev[]
    int path[MAX], len, cur;
    len = 0;
    cur = best;
    while (cur != -1)
    {
        path[len] = cur;
        len++;
        cur = prev[cur];
    }

    printf("\nNearest Parking: %s\n", name[best]);
    printf("Distance: %d\n", bestDist);
    printf("Free spots: %d / %d\n", avail_spots[best], total_spots[best]);
    printf("Rate: %.2f per hour\n", rate[best]);
    printf("Route: ");
    for (i = len - 1; i >= 0; i--)
    {
        printf("%s", name[path[i]]);
        if (i != 0)
            printf(" -> ");
    }
    printf("\n");
}

// show the graph as adjacency matrix
void displayMap()
{
    int i, j;
    printf("\nCity Map:\n");
    printf("%15s", " ");
    for (j = 0; j < n; j++)
        printf("%10s", name[j]);
    printf("\n");

    for (i = 0; i < n; i++)
    {
        printf("%15s", name[i]);
        for (j = 0; j < n; j++)
        {
            if (graph[i][j] == INF)
                printf("%10s", "INF");
            else
                printf("%10d", graph[i][j]);
        }
        printf("\n");
    }

    // show parking status
    printf("\nParking Lots:\n");
    for (i = 0; i < n; i++)
    {
        if (is_parking[i] == 1)
        {
            printf("  %s - %d/%d spots free\n", name[i], avail_spots[i], total_spots[i]);
        }
    }
}

// show status of all parking lots
void showParkingStatus()
{
    int i, found;
    found = 0;

    printf("\n--- Parking Lot Status ---\n");
    printf("%-20s %-10s %-10s %-10s\n", "Name", "Total", "Free", "Rate/hr");
    printf("----------------------------------------------------\n");

    for (i = 0; i < n; i++)
    {
        if (is_parking[i] == 1)
        {
            found = 1;
            printf("%-20s %-10d %-10d %-10.2f", name[i], total_spots[i], avail_spots[i], rate[i]);
            if (avail_spots[i] == 0)
                printf("  FULL");
            else
                printf("  AVAILABLE");
            printf("\n");
        }
    }

    if (found == 0)
        printf("No parking lots added yet.\n");
}

// reserve a spot in a parking lot
void reserveSpot()
{
    char lot[50], vehicle[20];
    int hours, idx, spotNo;
    float cost;
    int i;

    printf("Enter parking lot name: ");
    scanf("%s", lot);

    idx = find(lot);
    if (idx == -1 || is_parking[idx] == 0)
    {
        printf("Not a valid parking lot!\n");
        return;
    }
    if (avail_spots[idx] == 0)
    {
        printf("Parking lot is full!\n");
        return;
    }

    printf("Enter vehicle number: ");
    scanf("%s", vehicle);

    // check if already reserved
    for (i = 0; i < res_count; i++)
    {
        if (res_lot[i] == idx && strcmp(res_vehicle[i], vehicle) == 0)
        {
            printf("This vehicle already has a reservation here!\n");
            return;
        }
    }

    printf("Enter number of hours: ");
    scanf("%d", &hours);

    // assign next spot number
    spotNo = total_spots[idx] - avail_spots[idx] + 1;

    // save reservation
    strcpy(res_vehicle[res_count], vehicle);
    res_lot[res_count] = idx;
    res_spot[res_count] = spotNo;
    res_hours[res_count] = hours;
    res_count++;

    avail_spots[idx]--; // one spot taken

    cost = hours * rate[idx];

    printf("\n--- Reservation Confirmed ---\n");
    printf("Vehicle  : %s\n", vehicle);
    printf("Lot      : %s\n", lot);
    printf("Spot No  : %d\n", spotNo);
    printf("Hours    : %d\n", hours);
    printf("Total Cost: %.2f\n", cost);
}

// calculate cost for parking at a lot
void calculateCost()
{
    char lot[50];
    int hours, idx, i;
    float cost;

    printf("Enter parking lot name: ");
    scanf("%s", lot);

    idx = find(lot);
    if (idx == -1 || is_parking[idx] == 0)
    {
        printf("Not a valid parking lot!\n");
        return;
    }

    printf("Enter number of hours: ");
    scanf("%d", &hours);

    cost = hours * rate[idx];

    printf("\n--- Cost Calculation ---\n");
    printf("Lot       : %s\n", lot);
    printf("Rate/hr   : %.2f\n", rate[idx]);
    printf("Hours     : %d\n", hours);
    printf("Total Cost: %.2f\n", cost);

    // compare with other lots
    printf("\nOther lots for same hours:\n");
    for (i = 0; i < n; i++)
    {
        if (i != idx && is_parking[i] == 1)
        {
            float c = hours * rate[i];
            printf("  %s: %.2f", name[i], c);
            if (c < cost)
                printf("  (cheaper)");
            printf("\n");
        }
    }
}

int main()
{
    int ch;
    init();

    printf("=== Smart Parking Finder ===\n");

    do
    {
        printf("\n--- Menu ---\n");
        printf("1. Add Location\n");
        printf("2. Add Road\n");
        printf("3. Find Nearest Parking\n");
        printf("4. Display Map\n");
        printf("5. Show Parking Status\n");
        printf("6. Reserve a Spot\n");
        printf("7. Calculate Cost\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        if (ch == 1)
            addLocation();
        else if (ch == 2)
            addRoad();
        else if (ch == 3)
            findParking();
        else if (ch == 4)
            displayMap();
        else if (ch == 5)
            showParkingStatus();
        else if (ch == 6)
            reserveSpot();
        else if (ch == 7)
            calculateCost();
        else if (ch == 8)
            printf("Bye!\n");
        else
            printf("Wrong choice!\n");

    } while (ch != 8);

    return 0;
}