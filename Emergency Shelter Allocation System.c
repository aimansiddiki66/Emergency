#include <stdio.h>
#include <string.h>

#define MAX_GROUPS 100
#define MAX_CAPACITY 500

typedef struct
{
    int id;
    char name[50];
    int people;
    int priority;
} Group;

Group groups[MAX_GROUPS];
int groupCount = 0;

/* ---------- Utility Functions ---------- */

int idExists(int id)
{
    for (int i = 0; i < groupCount; i++)
    {
        if (groups[i].id == id)
            return 1;
    }

    return 0;
}

void printLine()
{
    printf("------------------------------------------------------------\n");
}

/* ---------- Add Group ---------- */

void addGroup()
{
    if (groupCount >= MAX_GROUPS)
    {
        printf("\nGroup limit reached.\n");
        return;
    }

    Group g;

    printf("\n========== ADD EMERGENCY GROUP ==========\n");

    printf("Enter Group ID: ");
    scanf("%d", &g.id);

    if (idExists(g.id))
    {
        printf("This ID already exists. Please use another ID.\n");
        return;
    }

    printf("Enter Group Name: ");
    scanf(" %[^\n]", g.name);

    printf("Enter Number of People: ");
    scanf("%d", &g.people);

    printf("Enter Priority Score (1-100): ");
    scanf("%d", &g.priority);

    if (g.people <= 0)
    {
        printf("Number of people must be greater than 0.\n");
        return;
    }

    if (g.priority < 1 || g.priority > 100)
    {
        printf("Priority must be between 1 and 100.\n");
        return;
    }

    groups[groupCount] = g;
    groupCount++;

    printf("\nGroup added successfully.\n");
}

/* ---------- Display Groups ---------- */

void displayGroups()
{
    if (groupCount == 0)
    {
        printf("\nNo emergency groups available.\n");
        return;
    }

    printf("\n================ EMERGENCY GROUPS ================\n");

    printf("%-6s %-20s %-10s %-10s\n",
           "ID", "Group Name", "People", "Priority");

    printLine();

    for (int i = 0; i < groupCount; i++)
    {
        printf("%-6d %-20s %-10d %-10d\n",
               groups[i].id,
               groups[i].name,
               groups[i].people,
               groups[i].priority);
    }

    printLine();
}

/* ---------- Linear Search ---------- */

void linearSearch()
{
    if (groupCount == 0)
    {
        printf("\nNo groups available for searching.\n");
        return;
    }

    int id;

    printf("\n========== LINEAR SEARCH ==========\n");
    printf("Enter Group ID: ");
    scanf("%d", &id);

    for (int i = 0; i < groupCount; i++)
    {
        if (groups[i].id == id)
        {
            printf("\nGroup Found!\n");
            printLine();

            printf("ID       : %d\n", groups[i].id);
            printf("Name     : %s\n", groups[i].name);
            printf("People   : %d\n", groups[i].people);
            printf("Priority : %d\n", groups[i].priority);

            return;
        }
    }

    printf("\nGroup ID %d was not found.\n", id);
}

/* ---------- Sort by ID for Binary Search ---------- */

void sortByID(Group arr[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j].id > arr[j + 1].id)
            {
                Group temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

/* ---------- Binary Search ---------- */

void binarySearch()
{
    if (groupCount == 0)
    {
        printf("\nNo groups available for searching.\n");
        return;
    }

    Group temp[MAX_GROUPS];

    for (int i = 0; i < groupCount; i++)
        temp[i] = groups[i];

    sortByID(temp, groupCount);

    int id;

    printf("\n========== BINARY SEARCH ==========\n");
    printf("Enter Group ID: ");
    scanf("%d", &id);

    int left = 0;
    int right = groupCount - 1;

    while (left <= right)
    {
        int mid = (left + right) / 2;

        if (temp[mid].id == id)
        {
            printf("\nGroup Found!\n");
            printLine();

            printf("ID       : %d\n", temp[mid].id);
            printf("Name     : %s\n", temp[mid].name);
            printf("People   : %d\n", temp[mid].people);
     printf("Priority : %d\n", temp[mid].priority);

            return;
        }

        if (temp[mid].id < id)
            left = mid + 1;
        else
            right = mid - 1;
    }

    printf("\nGroup ID %d was not found.\n", id);
}

/* ---------- Bubble Sort by Priority ---------- */

void sortByPriority()
{
    if (groupCount == 0)
    {
        printf("\nNo groups available for sorting.\n");
        return;
    }

    Group temp[MAX_GROUPS];

    for (int i = 0; i < groupCount; i++)
        temp[i] = groups[i];

    for (int i = 0; i < groupCount - 1; i++)
    {
        for (int j = 0; j < groupCount - i - 1; j++)
        {
            if (temp[j].priority < temp[j + 1].priority)
            {
                Group t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    printf("\n========== GROUPS SORTED BY PRIORITY ==========\n");

    printf("%-6s %-20s %-10s %-10s\n",
           "ID", "Group Name", "People", "Priority");

    printLine();

    for (int i = 0; i < groupCount; i++)
    {
        printf("%-6d %-20s %-10d %-10d\n",
               temp[i].id,
               temp[i].name,
               temp[i].people,
               temp[i].priority);
    }

    printLine();
}

/* ---------- Greedy Allocation ---------- */

void greedyAllocation()
{
    if (groupCount == 0)
    {
        printf("\nNo groups available.\n");
        return;
    }

    int capacity;

    printf("\n========== GREEDY ALLOCATION ==========\n");
    printf("Enter Shelter Capacity: ");
    scanf("%d", &capacity);

    if (capacity <= 0 || capacity > MAX_CAPACITY)
    {
        printf("Invalid shelter capacity.\n");
        return;
    }

    Group temp[MAX_GROUPS];

    for (int i = 0; i < groupCount; i++)
        temp[i] = groups[i];

    /*
       Greedy strategy:
       Select groups according to Priority / People.
    */

    for (int i = 0; i < groupCount - 1; i++)
    {
        for (int j = 0; j < groupCount - i - 1; j++)
        {
            double r1 =
                (double)temp[j].priority / temp[j].people;

            double r2 =
                (double)temp[j + 1].priority / temp[j + 1].people;

            if (r1 < r2)
            {
                Group t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    int used = 0;
    int totalPriority = 0;
    int selected = 0;

    printf("\n========== GREEDY PLAN ==========\n");

    printf("%-6s %-20s %-10s %-10s\n",
           "ID", "Group Name", "People", "Priority");

    printLine();

    for (int i = 0; i < groupCount; i++)
    {
        if (used + temp[i].people <= capacity)
        {
            printf("%-6d %-20s %-10d %-10d\n",
                   temp[i].id,
                   temp[i].name,
                   temp[i].people,
                   temp[i].priority);

            used += temp[i].people;
            totalPriority += temp[i].priority;
            selected++;
        }
    }

    if (selected == 0)
    {
        printf("No group can fit inside the shelter.\n");
        return;
    }

    printLine();

    printf("People Accommodated : %d / %d\n",
           used, capacity);

    printf("Total Priority      : %d\n",
           totalPriority);

    printf("Unused Capacity     : %d\n",
           capacity - used);
}

/* ---------- Dynamic Programming ---------- */

void dynamicProgramming()
{
    if (groupCount == 0)
    {
        printf("\nNo groups available.\n");
        return;
    }

    int capacity;

    printf("\n========== DYNAMIC PROGRAMMING ==========\n");
    printf("Enter Shelter Capacity: ");
    scanf("%d", &capacity);

    if (capacity <= 0 || capacity > MAX_CAPACITY)
    {
        printf("Invalid shelter capacity.\n");
        return;
    }

    /*
       DP[i][c] =
       maximum priority using first i groups
       with capacity c.
    */

    int dp[MAX_GROUPS + 1][MAX_CAPACITY + 1] = {0};

    for (int i = 1; i <= groupCount; i++)
    {
        int people = groups[i - 1].people;
        int priority =
        groups[i - 1].priority;

        for (int c = 0; c <= capacity; c++)
        {
            /* Do not select this group */
            dp[i][c] = dp[i - 1][c];

            /* Select this group if it fits */
            if (people <= c)
            {
                int take =
                    dp[i - 1][c - people] + priority;

                if (take > dp[i][c])
                    dp[i][c] = take;
            }
        }
    }

    int bestPriority = dp[groupCount][capacity];

    if (bestPriority == 0)
    {
        printf("\nNo group can fit inside the shelter.\n");
        return;
    }

    /* Find selected groups */
    int selected[MAX_GROUPS] = {0};

    int c = capacity;

    for (int i = groupCount; i >= 1; i--)
    {
        if (dp[i][c] != dp[i - 1][c])
        {
            selected[i - 1] = 1;
            c -= groups[i - 1].people;
        }
    }

    int used = 0;

    printf("\n========== OPTIMAL SHELTER PLAN ==========\n");

    printf("%-6s %-20s %-10s %-10s\n",
           "ID", "Group Name", "People", "Priority");

    printLine();

    for (int i = 0; i < groupCount; i++)
    {
        if (selected[i])
        {
            printf("%-6d %-20s %-10d %-10d\n",
                   groups[i].id,
                   groups[i].name,
                   groups[i].people,
                   groups[i].priority);

            used += groups[i].people;
        }
    }

    printLine();

    printf("People Accommodated : %d / %d\n",
           used, capacity);

    printf("Total Priority      : %d\n",
           bestPriority);

    printf("Unused Capacity     : %d\n",
           capacity - used);
}

/* ---------- Greedy Value for Comparison ---------- */

int getGreedyValue(int capacity)
{
    Group temp[MAX_GROUPS];

    for (int i = 0; i < groupCount; i++)
        temp[i] = groups[i];

    for (int i = 0; i < groupCount - 1; i++)
    {
        for (int j = 0; j < groupCount - i - 1; j++)
        {
            double r1 =
                (double)temp[j].priority / temp[j].people;

            double r2 =
                (double)temp[j + 1].priority /
                temp[j + 1].people;

            if (r1 < r2)
            {
                Group t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    int used = 0;
    int value = 0;

    for (int i = 0; i < groupCount; i++)
    {
        if (used + temp[i].people <= capacity)
        {
            used += temp[i].people;
            value += temp[i].priority;
        }
    }

    return value;
}

/* ---------- DP Value for Comparison ---------- */

int getDPValue(int capacity)
{
    int dp[MAX_GROUPS + 1][MAX_CAPACITY + 1] = {0};

    for (int i = 1; i <= groupCount; i++)
    {
        int people = groups[i - 1].people;
        int priority = groups[i - 1].priority;

        for (int c = 0; c <= capacity; c++)
        {
            dp[i][c] = dp[i - 1][c];

            if (people <= c)
            {
                int take =
                    dp[i - 1][c - people] + priority;

                if (take > dp[i][c])
                    dp[i][c] = take;
            }
        }
    }

    return dp[groupCount][capacity];
}

/* ---------- Compare Algorithms ---------- */

void compareAlgorithms()
{
    if (groupCount == 0)
    {
        printf("\nNo groups available for comparison.\n");
        return;
    }

    int capacity;

    printf("\n========== GREEDY VS DP ==========\n");
    printf("Enter Shelter Capacity: ");
    scanf("%d", &capacity);

    if (capacity <= 0 || capacity > MAX_CAPACITY)
    {
        printf("Invalid shelter capacity.\n");
        return;
    }

    int greedy = getGreedyValue(capacity);
    int dp = getDPValue(capacity);

    printf("\n============================================\n");
    printf("              ALGORITHM COMPARISON\n");
    printf("============================================\n");

    printf("Shelter Capacity    : %d\n", capacity);
    printf("Greedy Total Priority : %d\n", greedy);
    printf("DP Total Priority     : %d\n", dp);

    printLine();
    if (dp > greedy)
    {
        printf("Result: DP found a better solution.\n");
        printf("Difference: %d priority points.\n",
               dp - greedy);
    }
    else if (greedy > dp)
    {
        printf("Result: Greedy performed better for this input.\n");
    }
    else
    {
        printf("Result: Both algorithms produced the same value.\n");
    }

    printf("============================================\n");
}

/* ---------- Main Menu ---------- */

int main()
{
    int choice;

    printf("\n");
    printf("============================================================\n");
    printf("       EMERGENCY SHELTER ALLOCATION SYSTEM\n");
    printf("============================================================\n");

    while (1)
    {
        printf("\n---------------------- MAIN MENU ----------------------\n");

        printf("1. Add Emergency Group\n");
        printf("2. Display All Groups\n");
        printf("3. Search Group (Linear)\n");
        printf("4. Search Group (Binary)\n");
        printf("5. Sort by Priority\n");
        printf("6. Quick Shelter Allocation\n");
        printf("7. Optimal Shelter Allocation\n");
        printf("8. Allocation Comparison\n");
        printf("9. Exit\n");

        printf("--------------------------------------------------------\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addGroup();
                break;

            case 2:
                displayGroups();
                break;

            case 3:
                linearSearch();
                break;

            case 4:
                binarySearch();
                break;

            case 5:
                sortByPriority();
                break;

            case 6:
                greedyAllocation();
                break;

            case 7:
                dynamicProgramming();
                break;

            case 8:
                compareAlgorithms();
                break;

            case 9:
                printf("\nThank you for using the system.\n");
                return 0;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}
