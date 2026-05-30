#include "debug.h"

/*! This is a top down mmo in which you can control diverse npcs */

/* The root object that helps with serialization/deserialization */
struct object_t {
    enum type_t : int64_t {
    };
    type_t object_type_m;

    virtual ~object_t() {}
};

using object_p = std::shared_ptr<object_t>;

/*! Skill are either required or at least influence almost any action
 * - Skills and their level are kept upon character death. And can be used by the player
 * - Skills have a level
 * - Skills degrade upon death
 * - Skills may become innactive upon degradation, meaning, you need to proceed to activate
 * them
 * - Skills may pe optained upon diverse quest
 * - Some skills may require diverse classes
 * */
struct skill_t {
    enum type_t : int64_t {
    };
    type_t skill_type_m;
};

using skill_p = std::shared_ptr<skill_t>;

/*! Classes are specific requirements to characters that are needed to have som
 * jobs 
 * - some classes are mutually exclusive
 * - some classes require other classes  */
struct class_t {
    enum type_t : int64_t {
    };
    type_t class_type_m;
    bool active = false;

    virtual ~class_t() {}
};
using class_p = std::shared_ptr<class_t>;

/* OBS: Physical attacks and mana attacks have a specific bound limit. Some magic is
compatible only with specif*/

/* --- */

/* Working class, can not directly influence country-wide politics */
struct commoner_t : public class_t {};

/* Fighters, rules of diverse sub-regions, they can't hold commoner-specific
jobs, but they can influence politics and can use nobility-available tools via mana,
which most nobels have. */
struct noble_t : public class_t {};

/* Royal family leads the country.
- OBS: there are enough royals and nobels that do not directly participate in the leading
process of teritory, but instead mostly hone their skills and organize diverse things. */
struct royal_t : public noble_t {};

/* --- */

/*!
 * - need to be commoners
 * - only allowed one workshop(house or whatever) into each city
 * - mutually exclusive with farmers */
class trader_t : public class_t {};
class merchant_t : public trader_t {};
class cariage_trader_t : public trader_t {};

/*!
 * - similar to above
 * - expected to be held as secondary characters to boost diverse areas
 * - AI-s produce usual level things, say with 30% eficiency, but if a
 * player controlled character goes beyond, then commoners around start
 * to get a boost too in that specific field. */
class craftmen_t : public class_t {};
class blacksmith_t : public craftmen_t {};
class carpenter_t : public craftmen_t {};
/* ... */

/* - Can only have one land, but big as it can grow in a duchy
   - Can sell things to the cities in the duchy */
class farmer_t : public class_t {};

/* --- */

/*!
 * - work with magic
 * - those who rule have boost-magic available as well as
 * beeing required to supply mana to the buildings they have in
 * possesion, meaning their mana capacity is lower and il-suited
 * for fights
 */
class scholar_t : public class_t {};
class mage_t : public class_t {};

/*!
 * - time expensive and degrades over time, ill-suited for
 * merchants, craftsmen, etc.
 */
class warior_t : public class_t {};
class soldier_t : public class_t {};
class knight_t : public class_t {};

/* can create art that can be sold and held by different players.
This art has a cost of creating it per piece */
class artist_t : public class_t {};

/*! Jobs give specific types of incomes
 * - you need a specific class to get a job
 */
struct job_t {
    enum type_t : int64_t {
    };
    type_t type_m;

    virtual ~job_t() {}
};

using job_p = std::shared_ptr<job_t>;

/*! Characters are living, "thinking" things in the game.
 * - characters have jobs (from which they get an income of
 * some type
 * - characters can spawn (on birth) and can be possesed by
 * players )
 *
 */
struct character_t {
    enum type_t : int64_t {
    };
    type_t character_type_m;
    int leve_m = 0;
    int age_days_m = 0;
    std::string name_m;
    std::vector<class_t> classes_m;
    std::vector<job_p> jobs_m;
    std::vector<skill_p> skills_m;

    virtual ~character_t() {}
};

using character_p = std::shared_ptr<character_t>;

/*! A player controls characters, (one of each job type)
 * - players also can give messages to each-other
 * - players can have only 5 characters, each (with some restrictions,
 * players can't have two royality characters for example) [no, even better
 * players have a character cost that can not be exceeded by the sum of the
 * characters]
 * - players can posses characters only between 5 and 7 years, beyond that point
 * the character can be un-possesed, but no longer possesed
 */
struct player_t {
    std::vector<character_p> chars;

    virtual ~player_t() {}
};

using player_p = std::shared_ptr<player_t>;

int main(int argc, char const *argv[]) {
    (void)argc;
    (void)argv;

    /* Code plan:
    - Have a top down map on the main view, for buildings,
    tools, interactions, etc.
    - Have "menus" in game: maps, shop shelves, etc, for interactions
    - Put Imgui on top for buttons for now, but expect them to move to
    in-game later
    - Make a draw tool that will help with constructing the assets:
        - grid with snap-points for drawing all in game assets: made with
        all the things in the imagui options (circles, filled circles, etc.)
    - ignore sounds for now */

    return 0;
}