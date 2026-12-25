#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 10

typedef struct {
    char name[50];
    int hp;
    int attack;
} Character;

typedef struct {
    char name[50];
    int cost;
} Item;

static int read_int(const char *prompt)
{
    char line[100];
    char *end;
    long value;

    for (;;)
    {
        printf("%s", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            return -1;
        }

        value = strtol(line, &end, 10);
        if (end != line && (*end == '\n' || *end == '\0'))
        {
            return (int)value;
        }

        printf("Please enter a valid number.\n");
    }
}

static int add_to_inventory(Item inventory[MAX_INVENTORY],
                            int *inventory_count, Item item)
{
    if (*inventory_count >= MAX_INVENTORY)
    {
        printf("Your inventory is full.\n");
        return 0;
    }

    inventory[*inventory_count] = item;
    (*inventory_count)++;
    return 1;
}

static void fight(Character *player, Character enemy)
{
    int choice;

    printf("\nA wild %s attacked you!\n", enemy.name);

    while (player->hp > 0 && enemy.hp > 0)
    {
        printf("\nYour HP: %d | %s HP: %d\n",
               player->hp, enemy.name, enemy.hp);
        printf("1. Attack\n");
        printf("2. Use Healing Potion\n");
        printf("3. Run away\n");

        choice = read_int("Enter your choice: ");

        if (choice == 1)
        {
            enemy.hp -= player->attack;
            printf("You attacked %s and dealt %d damage!\n",
                   enemy.name, player->attack);
        }
        else if (choice == 2)
        {
            printf("Healing Potions are used from the Inventory menu.\n");
            continue;
        }
        else if (choice == 3)
        {
            printf("You ran away successfully!\n");
            return;
        }
        else
        {
            printf("Invalid choice.\n");
            continue;
        }

        if (enemy.hp <= 0)
        {
            printf("You defeated the %s!\n", enemy.name);
            return;
        }

        player->hp -= enemy.attack;
        printf("%s attacked you and dealt %d damage!\n",
               enemy.name, enemy.attack);
    }

    if (player->hp <= 0)
    {
        printf("You were defeated!\n");
    }
}

int main(void)
{
    char name[50];
    Character races[2] = {
        {"Human", 100, 50},
        {"Giant", 75, 125}
    };
    Character enemies[3] = {
        {"Orc", 100, 10},
        {"Goblin", 120, 15},
        {"Skeleton", 75, 35}
    };
    Item shop_items[3] = {
        {"Healing Potion", 50},
        {"Damage Potion", 75},
        {"Basic Sword", 35}
    };
    Item inventory[MAX_INVENTORY];
    int inventory_count = 0;
    int gold = 100;
    int choice;

    srand((unsigned int)time(NULL));

    printf("Please enter your Username: ");
    if (fgets(name, sizeof(name), stdin) != NULL)
    {
        name[strcspn(name, "\n")] = '\0';
    }

    Character player = races[rand() % 2];
    int max_hp = player.hp;

    printf("Welcome to the game, %s\n", name);
    printf("Your race is: %s\n", player.name);
    printf("Gold: %d\n", gold);

    while ((choice = read_int(
                "\n1. Explore\n"
                "2. Check Inventory\n"
                "3. Visit Shop\n"
                "4. Exit\n"
                "Enter your choice: ")) != 4)
    {
        if (choice == 1)
        {
            if (player.hp <= 0)
            {
                printf("You have no HP left. A healer restores you.\n");
                player.hp = max_hp;
            }

            printf("You decided to explore!\n");
            Character enemy = enemies[rand() % 3];
            fight(&player, enemy);

            if (player.hp <= 0)
            {
                player.hp = max_hp;
                printf("You woke up at the inn with %d HP.\n", player.hp);
            }
        }
        else if (choice == 2)
        {
            if (inventory_count == 0)
            {
                printf("Your inventory is empty.\n");
                continue;
            }

            printf("\nInventory:\n");
            for (int i = 0; i < inventory_count; i++)
            {
                printf("%d. %s\n", i + 1, inventory[i].name);
            }

            choice = read_int(
                "Enter an item number to use, or 0 to cancel: ");

            if (choice > 0 && choice <= inventory_count)
            {
                Item used = inventory[choice - 1];

                if (strcmp(used.name, "Healing Potion") == 0)
                {
                    player.hp += 30;
                    if (player.hp > max_hp)
                    {
                        player.hp = max_hp;
                    }
                    printf("You used a Healing Potion. Your HP is now %d.\n",
                           player.hp);

                    for (int i = choice - 1; i < inventory_count - 1; i++)
                    {
                        inventory[i] = inventory[i + 1];
                    }
                    inventory_count--;
                }
                else
                {
                    printf("That item cannot be used from the inventory menu.\n");
                }
            }
        }
        else if (choice == 3)
        {
            printf("\nShop - Gold: %d\n", gold);
            for (int i = 0; i < 3; i++)
            {
                printf("%d. %s - %d gold\n",
                       i + 1, shop_items[i].name, shop_items[i].cost);
            }

            choice = read_int(
                "Enter an item number to buy, or 0 to leave: ");

            if (choice >= 1 && choice <= 3)
            {
                Item selected = shop_items[choice - 1];

                if (gold >= selected.cost)
                {
                    if (add_to_inventory(inventory,
                                          &inventory_count, selected))
                    {
                        gold -= selected.cost;
                        printf("You bought %s. Gold remaining: %d\n",
                               selected.name, gold);
                    }
                }
                else
                {
                    printf("You do not have enough gold.\n");
                }
            }
        }
        else if (choice == -1)
        {
            printf("Input ended. Goodbye!\n");
            break;
        }
        else
        {
            printf("Invalid menu choice.\n");
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}
