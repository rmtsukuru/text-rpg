#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "types.h"
#include "functions.h"


char* locations[] = {
    "Whispering Fields",
    "Cave"
};

void colorTest() {
    printf("\x1b[31mtest\033[0ming\n");
}

void printStats(Adventurer* pc) {
    char* pronoun = getStringFromPronoun(pc->pronoun);
    int remaining_exp = getRemainingExpForNextLevel(pc);
    char next_exp[30] = "";
    if (remaining_exp > 0) {
        sprintf(next_exp, "(%d for next level)", remaining_exp);
    }
    printf("%s (%s)  Level %d %s (%s)\n", pc->name, pronoun, getLevel(pc), getClassName(pc), getBackgroundData(pc->background)->name);
    printf("HP %d/%d   EXP %d %s\n", pc->hp, pc->max_hp, pc->exp, next_exp);
    printf("Strength:     %2d   Dexterity: %2d   Vitality: %2d   Spirit: %2d\n", pc->attributes.str, pc->attributes.dex, pc->attributes.vit, pc->attributes.spr);
    printf("Intelligence: %2d   Awareness: %2d   Charm:    %2d   Luck:   %2d\n", pc->attributes.intel, pc->attributes.awa, pc->attributes.cha, pc->attributes.lck);
    printf("Skills: ");
    for (int i = 0; i < pc->skills.length; i++) {
        if (i > 0 && i % 4 == 0) {
            printf("\n");
        }
        Skill skill_id = pc->skills.ranks[i].id;
        byte rank = pc->skills.ranks[i].rank;
        SkillData* skill = getSkillData(skill_id);
        printf("%s: %2d  ", skill->name, rank);
    }
    printf("\n");
    printf("Skill Points: %d\n", pc->skill_points);
}

void printPlayerInfo(Player* player) {
    printf("Current Location: %s\n", locations[player->location]);
    printf("Current Money: 元%d 羽%d\n", player->money, 0);
    printf("Party:\n");
    for (int i = 0; i < player->party.size; i++) {
        printStats(&player->party.party_members[i]);
        if (i < player->party.size - 1) {
            printf("\n");
        }
    }
}

int main(int argc, char* argv[]) {
    configureTextEncoding();
    srand(time(NULL));
    Config config;
    byte cliResult = parseCliArgs(argc, argv, &config);
    if (cliResult) {
        return 0;
    }

    colorTest();

    int money = 300, location = 0;

    Player player = createInitialPlayer(money, location, config.demo);

    printPlayerInfo(&player);
    cleanupPlayerData(&player);
}

