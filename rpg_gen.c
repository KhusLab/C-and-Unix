/**
 * Sci-Fi RPG Starship Crew Generator
 * Author: Dane Wilson
 *
 * This program generates a crew of 10 members for a sci-fi RPG game.
 * The user can customize the crew by assigning names, ranks, bridge positions,
 * and a captain. The final crew can be saved to a file.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Enumeration for ranks
typedef enum {
    SPACER,
    ENSIGN,
    LIEUTENANT,
    COMMANDER
} Rank;

// Enumeration for posts
typedef enum {
    CREWMAN,
    COMMS_OFFICER,
    NAV_OFFICER,
    ENG_OFFICER,
    SEC_OFFICER
} Post;

// Enumeration for races
typedef enum {
    TERRAN,
    MARTIAN,
    VENUSIAN,
    SATURIAN
} Race;

// Struct for abilities
typedef struct {
    int charisma;
    int intelligence;
    int strength;
    int psionics;
    int agility;
} Abilities;

// Struct for skills
typedef struct {
    int navigation;
    int engineering;
    int tactics;
    int leadership;
    int diplomacy;
} Skills;

// Struct for crewmembers
typedef struct Crewmember {
    char name[50];
    Race race;
    Abilities abilities;
    Skills skills;
    struct Crewmember* captain;
    Post post;
    Rank rank;
    int serviceNumber;
} Crewmember;

// Function prototypes
void generateCrew(Crewmember* crew, int crewSize);
void displayMenu();
void displayCrewTable(Crewmember* crew, int crewSize);
void assignName(Crewmember* crew, int crewSize, int crewNumber);
void assignCaptain(Crewmember* crew, int crewSize, int crewNumber);
void assignBridgePost(Crewmember* crew, int crewSize, int crewNumber);
void saveCrewToFile(Crewmember* crew, int crewSize);
void regenerateCrewmember(Crewmember* crew, int crewNumber);
int rollDie(int sides);
void setRaceAbilities(Abilities* abilities, Race race);
void calculateSkills(Skills* skills, Abilities abilities);
Rank rollRank();
int loadCrewFromFile(Crewmember** crew, int* crewSize);
int getSkillBonus(int avg);

int main(int argc, char* argv[]) {
    int crewSize = 10;
    Crewmember* crew = NULL;

    // Seed random number generator
    if (argc > 1) {
        srand(atoi(argv[1]));
    } else {
        srand(time(NULL));
    }

    // Try to load the crew from a file
    if (!loadCrewFromFile(&crew, &crewSize)) {
        // If the file couldn't be loaded, generate a new crew
        crew = (Crewmember*)malloc(crewSize * sizeof(Crewmember));
        generateCrew(crew, crewSize);
    }

    char choice;
    int crewNumber;

    do {
        displayMenu();
        scanf(" %c", &choice);

        switch (choice) {
            case 'D':
                displayCrewTable(crew, crewSize);
                break;
            case 'N':
                printf("Enter crewmember number: ");
                scanf("%d", &crewNumber);
                assignName(crew, crewSize, crewNumber - 1);
                break;
            case 'C':
                printf("Enter crewmember number: ");
                scanf("%d", &crewNumber);
                assignCaptain(crew, crewSize, crewNumber - 1);
                break;
            case 'B':
                printf("Enter crewmember number: ");
                scanf("%d", &crewNumber);
                assignBridgePost(crew, crewSize, crewNumber - 1);
                break;
            case 'S':
                saveCrewToFile(crew, crewSize);
                break;
            case 'R':
                printf("Enter crewmember number: ");
                scanf("%d", &crewNumber);
                regenerateCrewmember(crew, crewNumber - 1);
                break;
            case 'P':
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 'P');

    free(crew);
    return 0;
}

/**
 * Generates a crew of the specified size with random attributes.
 * @param crew Pointer to the crew array
 * @param crewSize Size of the crew
 */
void generateCrew(Crewmember* crew, int crewSize) {
    for (int i = 0; i < crewSize; i++) {
        sprintf(crew[i].name, "Crewman%d", i + 1);
        crew[i].race = (Race)(rand() % 4);
        crew[i].captain = NULL;
        crew[i].post = CREWMAN;
        crew[i].rank = rollRank();
        crew[i].serviceNumber = 100000 + i;

        crew[i].abilities.charisma = rollDie(6) + rollDie(6) + rollDie(6);
        crew[i].abilities.intelligence = rollDie(6) + rollDie(6) + rollDie(6);
        crew[i].abilities.strength = rollDie(6) + rollDie(6) + rollDie(6);
        crew[i].abilities.psionics = rollDie(6) + rollDie(6) + rollDie(6);
        crew[i].abilities.agility = rollDie(6) + rollDie(6) + rollDie(6);

        setRaceAbilities(&crew[i].abilities, crew[i].race);
        calculateSkills(&crew[i].skills, crew[i].abilities);
    }
}

/**
 * Displays the menu options for the user.
 */
void displayMenu() {
    printf("\nMenu Options:\n");
    printf("(D) Redisplay the table of crewmembers\n");
    printf("(N #) Provide a name for the specified crewmember\n");
    printf("(C #) Make the specified crewmember the captain\n");
    printf("(B #) Assign the specified crewmember to a bridge position\n");
    printf("(S) Save the crewmember list to a file\n");
    printf("(R #) Regenerate the given crewmember\n");
    printf("(P) Play the game (exit)\n");
    printf("Enter your choice: ");
}

/**
 * Displays the crew table with all crewmembers and their attributes.
 * @param crew Pointer to the crew array
 * @param crewSize Size of the crew
 */
void displayCrewTable(Crewmember* crew, int crewSize) {
    char* rankStrings[] = {"Spcr", "Ens", "Lt", "Comm"};
    char* postStrings[] = {"Crew", "Com", "Nav", "Eng", "Sec"};
    char* raceStrings[] = {"T", "M", "V", "S"};

    printf("\n%-8s%-4s%-4s  %-2s%-2s%-2s%-2s%-2s  %-2s%-2s%-2s%-2s%-2s  %-4s%-20s\n",
           "Captain", "Post", "Rank", "N", "E", "T", "L", "D", "C", "I", "S", "P", "A", "Race", "Name");

    for (int i = 0; i < crewSize; i++) {
        if (crew[i].captain == NULL) {
            printf("%-8s", "");
        } else {
            printf("%-8s", crew[i].captain->name);
        }

        printf("%-4s%-4s  %-2d%-2d%-2d%-2d%-2d  %-2d%-2d%-2d%-2d%-2d  %-4s%-20s\n",
               postStrings[crew[i].post],
               rankStrings[crew[i].rank],
               crew[i].skills.navigation,
               crew[i].skills.engineering,
               crew[i].skills.tactics,
               crew[i].skills.leadership,
               crew[i].skills.diplomacy,
               crew[i].abilities.charisma,
               crew[i].abilities.intelligence,
               crew[i].abilities.strength,
               crew[i].abilities.psionics,
               crew[i].abilities.agility,
               raceStrings[crew[i].race],
               crew[i].name);
    }
}

/**
 * Assigns a name to the specified crewmember.
 * @param crew Pointer to the crew array
 * @param crewSize Size of the crew
 * @param crewNumber Index of the crewmember to name
 */
void assignName(Crewmember* crew, int crewSize, int crewNumber) {
    if (crewNumber < 0 || crewNumber >= crewSize) {
        printf("Invalid crewmember number.\n");
        return;
    }

    printf("Enter name for Crewmember %d: ", crewNumber + 1);
    scanf(" %49[^\n]", crew[crewNumber].name);
}

/**
 * Assigns the specified crewmember as the captain.
 * @param crew Pointer to the crew array
 * @param crewSize Size of the crew
 * @param crewNumber Index of the crewmember to make captain
 */
void assignCaptain(Crewmember* crew, int crewSize, int crewNumber) {
    if (crewNumber < 0 || crewNumber >= crewSize) {
        printf("Invalid crewmember number.\n");
        return;
    }

    for (int i = 0; i < crewSize; i++) {
        crew[i].captain = &crew[crewNumber];
    }

    printf("%s is now the captain.\n", crew[crewNumber].name);
}

/**
 * Assigns the specified crewmember to a bridge position.
 * @param crew Pointer to the crew array
 * @param crewSize Size of the crew
 * @param crewNumber Index of the crewmember to assign
 */
void assignBridgePost(Crewmember* crew, int crewSize, int crewNumber) {
    if (crewNumber < 0 || crewNumber >= crewSize) {
        printf("Invalid crewmember number.\n");
        return;
    }

    char choice;
    printf("Bridge Positions:\n");
    printf("(N) Navigation Officer\n");
    printf("(C) Communications Officer\n");
    printf("(S) Security Officer\n");
    printf("(E) Engineering Officer\n");
    printf("Enter your choice: ");
    scanf(" %c", &choice);

    switch (choice) {
        case 'N':
            crew[crewNumber].post = NAV_OFFICER;
            break;
        case 'C':
            crew[crewNumber].post = COMMS_OFFICER;
            break;
        case 'S':
            crew[crewNumber].post = SEC_OFFICER;
            break;
        case 'E':
            crew[crewNumber].post = ENG_OFFICER;
            break;
        default:
            printf("Invalid choice.\n");
            return;
    }

    printf("%s is now the %s.\n", crew[crewNumber].name, crew[crewNumber].post == COMMS_OFFICER ? "Communications Officer" :
                                  crew[crewNumber].post == NAV_OFFICER ? "Navigation Officer" :
                                  crew[crewNumber].post == ENG_OFFICER ? "Engineering Officer" : "Security Officer");
}

/**
 * Saves the crew list to a file named "crewmember_list.txt".
 * @param crew Pointer to the crew array
 * @param crewSize Size of the crew
 */
void saveCrewToFile(Crewmember* crew, int crewSize) {
    FILE* file = fopen("crewmember_list.txt", "w");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    char* rankStrings[] = {"Spcr", "Ens", "Lt", "Comm"};
    char* postStrings[] = {"Crew", "Com", "Nav", "Eng", "Sec"};
    char* raceStrings[] = {"T", "M", "V", "S"};

    fprintf(file, "%-8s%-4s%-4s  %-2s%-2s%-2s%-2s%-2s  %-2s%-2s%-2s%-2s%-2s  %-4s%-20s\n",
            "Captain", "Post", "Rank", "N", "E", "T", "L", "D", "C", "I", "S", "P", "A", "Race", "Name");

    for (int i = 0; i < crewSize; i++) {
        if (crew[i].captain == NULL) {
            fprintf(file, "%-8s", "");
        } else {
            fprintf(file, "%-8s", crew[i].captain->name);
        }

        fprintf(file, "%-4s%-4s  %-2d%-2d%-2d%-2d%-2d  %-2d%-2d%-2d%-2d%-2d  %-4s%-20s\n",
                postStrings[crew[i].post],
                rankStrings[crew[i].rank],
                crew[i].skills.navigation,
                crew[i].skills.engineering,
                crew[i].skills.tactics,
                crew[i].skills.leadership,
                crew[i].skills.diplomacy,
                crew[i].abilities.charisma,
                crew[i].abilities.intelligence,
                crew[i].abilities.strength,
                crew[i].abilities.psionics,
                crew[i].abilities.agility,
                raceStrings[crew[i].race],
                crew[i].name);
    }

    fclose(file);
    printf("Crew list saved to crewmember_list.txt.\n");
}

/**
 * Regenerates the specified crewmember with new random attributes.
 * @param crew Pointer to the crew array
 * @param crewNumber Index of the crewmember to regenerate
 */
void regenerateCrewmember(Crewmember* crew, int crewNumber) {
    if (crewNumber < 0 || crewNumber >= 10) {
        printf("Invalid crewmember number.\n");
        return;
    }

    crew[crewNumber].race = (Race)(rand() % 4);
    crew[crewNumber].rank = rollRank();

    crew[crewNumber].abilities.charisma = rollDie(6) + rollDie(6) + rollDie(6);
    crew[crewNumber].abilities.intelligence = rollDie(6) + rollDie(6) + rollDie(6);
    crew[crewNumber].abilities.strength = rollDie(6) + rollDie(6) + rollDie(6);
    crew[crewNumber].abilities.psionics = rollDie(6) + rollDie(6) + rollDie(6);
    crew[crewNumber].abilities.agility = rollDie(6) + rollDie(6) + rollDie(6);

    setRaceAbilities(&crew[crewNumber].abilities, crew[crewNumber].race);
    calculateSkills(&crew[crewNumber].skills, crew[crewNumber].abilities);printf("Crewmember %d regenerated.\n", crewNumber + 1);
}

/**
 * Rolls a die with the specified number of sides.
 * @param sides Number of sides on the die
 * @return The result of the die roll
 */
int rollDie(int sides) {
    return (rand() % sides) + 1;
}

/**
 * Sets the racial ability modifiers for the given crewmember abilities.
 * @param abilities Pointer to the crewmember's abilities
 * @param race The crewmember's race
 */
void setRaceAbilities(Abilities* abilities, Race race) {
    switch (race) {
        case TERRAN:
            break;
        case MARTIAN:
            abilities->strength -= 2;
            abilities->psionics += 2;
            abilities->agility += 1;
            break;
        case VENUSIAN:
            abilities->charisma += 1;
            abilities->intelligence -= 1;
            abilities->strength += 1;
            abilities->psionics += 1;
            abilities->agility -= 1;
            break;
        case SATURIAN:
            abilities->charisma -= 1;
            abilities->intelligence += 2;
            abilities->strength -= 1;
            abilities->psionics += 1;
            break;
    }
}

/**
 * Calculates the skill values based on the crewmember's abilities.
 * @param skills Pointer to the crewmember's skills
 * @param abilities The crewmember's abilities
 */
void calculateSkills(Skills* skills, Abilities abilities) {
    int navAvg = (abilities.intelligence + abilities.psionics) / 2;
    int engAvg = (abilities.intelligence + abilities.agility) / 2;
    int tacticsAvg = (abilities.strength + abilities.agility) / 2;
    int leadershipAvg = (abilities.charisma + abilities.intelligence) / 2;
    int diplomacyAvg = (abilities.charisma + abilities.psionics) / 2;

    skills->navigation = getSkillBonus(navAvg);
    skills->engineering = getSkillBonus(engAvg);
    skills->tactics = getSkillBonus(tacticsAvg);
    skills->leadership = getSkillBonus(leadershipAvg);
    skills->diplomacy = getSkillBonus(diplomacyAvg);
}

/**
 * Determines the skill bonus based on the average of the critical abilities.
 * @param avg Average of the critical abilities
 * @return The skill bonus
 */
int getSkillBonus(int avg) {
    if (avg <= 3) {
        return -2;
    } else if (avg <= 6) {
        return -1;
    } else if (avg >= 15 && avg <= 17) {
        return 1;
    } else if (avg == 18) {
        return 2;
    } else {
        return 0;
    }
}

/**
 * Rolls for a random rank based on the given probabilities.
 * @return The rolled rank
 */
Rank rollRank() {
    int roll = rollDie(6) + rollDie(6);

    if (roll <= 7) {
        return SPACER;
    } else if (roll <= 10) {
        return ENSIGN;
    } else if (roll == 11) {
        return LIEUTENANT;
    } else {
        return COMMANDER;
    }
}

/**
 * Loads the crew list from the file "crewmember_list.txt".
 * @param crew Pointer to the crew array
 * @param crewSize Pointer to the variable storing the crew size
 * @return 1 if the file was loaded successfully, 0 otherwise
 */
int loadCrewFromFile(Crewmember** crew, int* crewSize) {
    FILE* file = fopen("crewmember_list.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }

    char line[256];
    fgets(line, sizeof(line), file); // Skip the header line

    *crewSize = 0;
    while (fgets(line, sizeof(line), file)) {
        (*crewSize)++;
    }

    rewind(file);
    fgets(line, sizeof(line), file); // Skip the header line again

    *crew = (Crewmember*)malloc(*crewSize * sizeof(Crewmember));

    int i = 0;
    while (fgets(line, sizeof(line), file)) {
        char captain[50];
        char post[5];
        char rank[5];
        int skills[5];
        int abilities[5];
        char race[5];
        char name[50];

        sscanf(line, "%s %s %s %d %d %d %d %d %d %d %d %d %d %s %s",
               captain, post, rank,
               &skills[0], &skills[1], &skills[2], &skills[3], &skills[4],
               &abilities[0], &abilities[1], &abilities[2], &abilities[3], &abilities[4],
               race, name);

        strcpy((*crew)[i].name, name);
        (*crew)[i].race = (Race)(race[0] == 'T' ? TERRAN : race[0] == 'M' ? MARTIAN : race[0] == 'V' ? VENUSIAN : SATURIAN);
        (*crew)[i].post = (Post)(post[0] == 'C' ? COMMS_OFFICER : post[0] == 'N' ? NAV_OFFICER : post[0] == 'E' ? ENG_OFFICER : post[0] == 'S' ? SEC_OFFICER : CREWMAN);
        (*crew)[i].rank = (Rank)(rank[0] == 'S' ? SPACER : rank[0] == 'E' ? ENSIGN : rank[0] == 'L' ? LIEUTENANT : COMMANDER);
        (*crew)[i].captain = NULL;
        (*crew)[i].serviceNumber = 100000 + i;

        (*crew)[i].skills.navigation = skills[0];
        (*crew)[i].skills.engineering = skills[1];
        (*crew)[i].skills.tactics = skills[2];
        (*crew)[i].skills.leadership = skills[3];
        (*crew)[i].skills.diplomacy = skills[4];

        (*crew)[i].abilities.charisma = abilities[0];
        (*crew)[i].abilities.intelligence = abilities[1];
        (*crew)[i].abilities.strength = abilities[2];
        (*crew)[i].abilities.psionics = abilities[3];
        (*crew)[i].abilities.agility = abilities[4];

        setRaceAbilities(&(*crew)[i].abilities, (*crew)[i].race);

        i++;
    }

    fclose(file);
    return 1;
}