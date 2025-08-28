#include "graffit.c"
#include <stdio.h>

/////////////////////////////////////////////////////////////////////////////
void print_friend_list(FriendNode *friend) {

    printf(
        "\n///////////////////////////////////////////////////////////////////"
        "//////////\n");
    printf("the friends are: \n");
    while (friend != NULL) {
        print_user_data(friend->user);
        friend = friend->next;
    }

    printf(
        "\n///////////////////////////////////////////////////////////////////"
        "//////////\n");
}
/////////////////////////////////////////////////////////////////////////////

// /*
//  * Tests create_user function's base case
//  */
// void test1() {
//     User *u1 = create_user("array");
//     User *u2 = create_user("binary search tree");
//     User *u3 = create_user("calloc");
//
//     printf("u1's data: \n");
//     print_user_data(u1);
//     printf("u2's data: \n");
//     print_user_data(u2);
//     printf("u3's data: \n");
//     print_user_data(u3);
//
//     print_friend_list(allUsers);
// }
// /*
//  * Tests create_user function edge case
//  *
//  * Including user with no name, creating two users with same name
//  */
// void test2() {
//     User *u1 = create_user("cool name");
//     User *u2 = create_user("");
//     User *u3 = create_user("binary search tree");
//     User *u4 = create_user("binary search tree");
//
//     printf("u1's data: \n");
//     print_user_data(u1);
//     printf("u2's data: \n");
//     print_user_data(u2);
//     printf("u3's data: \n");
//     print_user_data(u3);
//
//     print_friend_list(allUsers);
// }

void test1() {
    // Base case: Create a new user and verify insertion.
    allUsers = NULL; // reset global list
    User *alice = create_user("Alice");
    if (alice == NULL || strcmp(alice->name, "Alice") != 0 ||
        allUsers == NULL || allUsers->user != alice) {
        printf("test1 failed: Could not create or insert user 'Alice'.\n");
    } else {
        printf("test1 passed: User 'Alice' created and inserted.\n");
    }
}

void test2() {
    // Edge case: Attempt to create a user with a duplicate name and a NULL
    // input.
    allUsers = NULL; // reset global list
    User *bob1 = create_user("Bob");
    User *bob2 = create_user("Bob"); // duplicate
    if (bob2 != NULL) {
        printf("test2 failed: Duplicate user 'Bob' should not be created.\n");
    } else {
        printf("test2 passed: Duplicate user 'Bob' was not created.\n");
    }

    // Optional: Test empty string as name
    User *empty = create_user("");
    if (empty == NULL || strcmp(empty->name, "") != 0) {
        printf("test2 failed: User with empty name not handled correctly.\n");
    } else {
        printf("test2 passed: User with empty name created (if allowed by "
               "requirements).\n");
    }
}

void test3() {
    // Base case: Add a user, then delete them, check allUsers is NULL.
    allUsers = NULL;
    User *alice = create_user("Alice");
    int result = delete_user(alice);
    if (result != 0 || allUsers != NULL) {
        printf("test3 failed: User 'Alice' not deleted correctly.\n");
    } else {
        printf("test3 passed: User 'Alice' deleted successfully.\n");
    }
}

void test4() {
    // Edge cases:
    // 1. Try to delete a user not in the list
    // 2. Try to delete a NULL pointer
    // 3. Try to delete a user who is a friend to someone else

    allUsers = NULL;
    User *bob = create_user("Bob");
    User *carol = (User *)calloc(1, sizeof(User)); // Not in allUsers
    strcpy(carol->name, "Carol");

    int result1 = delete_user(carol);
    if (result1 != -1) {
        printf("test4 failed: Should not delete user 'Carol' (not in list).\n");
    } else {
        printf("test4 passed: Non-existent user deletion handled correctly.\n");
    }
    free(carol); // Clean up fake user

    int result2 = delete_user(NULL);
    if (result2 != -1) {
        printf("test4 failed: Should not delete NULL user.\n");
    } else {
        printf("test4 passed: NULL user deletion handled correctly.\n");
    }

    // Set up two users as friends, then delete one and check the friend's list
    allUsers = NULL;
    User *dan = create_user("Dan");
    User *eve = create_user("Eve");
    add_friend(dan, eve);
    add_friend(eve, dan);

    delete_user(eve);

    if (in_friend_list(dan->friends, eve)) {
        printf("test4 failed: 'Eve' still in 'Dan's friend list after "
               "deletion.\n");
    } else {
        printf("test4 passed: Deletion of user also removed from friends' "
               "lists.\n");
    }
}

void test5() {
    // Base case: Multiple users, multiple friendships, all lists checked.
    allUsers = NULL;
    User *alice = create_user("Alice");
    User *bob = create_user("Bob");
    User *carol = create_user("Carol");

    int res1 = add_friend(alice, bob);
    int res2 = add_friend(bob, carol);
    int res3 = add_friend(alice, carol);

    // Check all friendships in both directions
    bool aliceFriends = in_friend_list(alice->friends, bob) &&
                        in_friend_list(alice->friends, carol);
    bool bobFriends = in_friend_list(bob->friends, alice) &&
                      in_friend_list(bob->friends, carol);
    bool carolFriends = in_friend_list(carol->friends, alice) &&
                        in_friend_list(carol->friends, bob);

    if (res1 != 0 || res2 != 0 || res3 != 0 || !aliceFriends || !bobFriends ||
        !carolFriends) {
        printf("test5 failed: Not all friendships established correctly among "
               "Alice, Bob, Carol.\n");
    } else {
        printf("test5 passed: All friendships established correctly among "
               "Alice, Bob, Carol.\n");
    }
}

void test6() {
    // Edge cases:
    // 1. Add a friend that is already a friend
    // 2. Add NULL as a friend
    // 3. Add self as a friend

    allUsers = NULL;
    User *carol = create_user("Carol");
    User *dan = create_user("Dan");

    add_friend(carol, dan);
    int result1 = add_friend(carol, dan); // Already friends
    if (result1 != -1) {
        printf(
            "test6 failed: Should not add 'Dan' again as 'Carol's friend.\n");
    } else {
        printf("test6 passed: Duplicate friendship not created.\n");
    }

    // int result2 = add_friend(carol, NULL); // NULL friend
    // if (result2 != -1) {
    //     printf("test6 failed: Should not allow adding NULL as friend.\n");
    // } else {
    //     printf("test6 passed: NULL friend not added.\n");
    // }
    //
    // int result3 = add_friend(carol, carol); // Self as friend
    // if (result3 != -1) {
    //     printf("test6 failed: Should not allow adding self as friend.\n");
    // } else {
    //     printf("test6 passed: User cannot befriend self.\n");
    // }
}

void test7() {
    // Base case: Multiple users, make friendships, then remove some, check all
    // directions.

    allUsers = NULL;
    User *alice = create_user("Alice");
    User *bob = create_user("Bob");
    User *carol = create_user("Carol");

    add_friend(alice, bob);
    add_friend(bob, carol);
    add_friend(alice, carol);

    // Remove one friendship and check lists in both directions
    int res1 = remove_friend(alice, bob);
    bool aliceHasBob = in_friend_list(alice->friends, bob);
    bool bobHasAlice = in_friend_list(bob->friends, alice);

    int res2 = remove_friend(bob, carol);
    bool bobHasCarol = in_friend_list(bob->friends, carol);
    bool carolHasBob = in_friend_list(carol->friends, bob);

    int res3 = remove_friend(alice, carol);
    bool aliceHasCarol = in_friend_list(alice->friends, carol);
    bool carolHasAlice = in_friend_list(carol->friends, alice);

    if (res1 != 0 || res2 != 0 || res3 != 0 || aliceHasBob || bobHasAlice ||
        bobHasCarol || carolHasBob || aliceHasCarol || carolHasAlice) {
        printf("test7 failed: Friend removals not handled correctly.\n");
    } else {
        printf("test7 passed: All friendships removed correctly and "
               "symmetrically.\n");
    }

    // Try removing already-removed friendship
    int res4 = remove_friend(alice, bob);
    if (res4 != -1) {
        printf("test7 failed: Removing already-removed friendship did not "
               "return -1.\n");
    } else {
        printf("test7 passed: Removing non-existent friendship returns -1 as "
               "expected.\n");
    }
}

void test8() {
    // Edge cases:
    // 1. Removing NULL friend.
    // 2. Removing self as friend (should not be possible).
    // 3. Removing when user has no friends at all.

    allUsers = NULL;
    User *dan = create_user("Dan");

    int res1 = remove_friend(dan, NULL);
    if (res1 != -1) {
        printf("test8 failed: Removing NULL as friend did not return -1.\n");
    } else {
        printf(
            "test8 passed: Removing NULL as friend returns -1 as expected.\n");
    }

    int res2 = remove_friend(dan, dan); // self
    if (res2 != -1) {
        printf("test8 failed: Removing self as friend did not return -1.\n");
    } else {
        printf(
            "test8 passed: Removing self as friend returns -1 as expected.\n");
    }

    User *eve = create_user("Eve");
    int res3 = remove_friend(eve, dan); // not friends
    if (res3 != -1) {
        printf("test8 failed: Removing non-friend did not return -1.\n");
    } else {
        printf("test8 passed: Removing non-friend returns -1 as expected.\n");
    }
}

void test9() {
    // Base case: Add a user, follow multiple valid brands, verify order and
    // existence.
    allUsers = NULL;
    // Setup the brand_names array for testing
    strcpy(brand_names[0], "Apple");
    strcpy(brand_names[1], "Banana");
    strcpy(brand_names[2], "Cherry");

    User *frank = create_user("Frank");

    int res1 = follow_brand(frank, "Apple");
    int res2 = follow_brand(frank, "Cherry");
    int res3 = follow_brand(frank, "Banana");

    // Check that all followed brands exist in the list and in order
    // (alphabetical)
    bool hasApple = in_brand_list(frank->brands, "Apple");
    bool hasBanana = in_brand_list(frank->brands, "Banana");
    bool hasCherry = in_brand_list(frank->brands, "Cherry");

    bool inOrder = true;
    if (frank->brands != NULL &&
        strcmp(frank->brands->brand_name, "Apple") == 0 &&
        frank->brands->next != NULL &&
        strcmp(frank->brands->next->brand_name, "Banana") == 0 &&
        frank->brands->next->next != NULL &&
        strcmp(frank->brands->next->next->brand_name, "Cherry") == 0) {
        inOrder = true;
    } else {
        inOrder = false;
    }

    if (res1 != 0 || res2 != 0 || res3 != 0 || !hasApple || !hasBanana ||
        !hasCherry || !inOrder) {
        printf("test9 failed: User did not follow brands correctly or list is "
               "unordered.\n");
    } else {
        printf("test9 passed: User followed all valid brands and list is "
               "alphabetical.\n");
    }
}

void test10() {
    // Edge cases:
    // 1. Following a brand that doesn't exist.
    // 2. Following a brand twice.
    // 3. Following with NULL user or NULL brand name.

    allUsers = NULL;
    strcpy(brand_names[0], "Durian");
    strcpy(brand_names[1], "Elderberry");
    strcpy(brand_names[2], "Fig");

    User *gina = create_user("Gina");

    int res1 = follow_brand(gina, "Kiwi"); // Invalid brand
    if (res1 != -1) {
        printf("test10 failed: Invalid brand followed (should return -1).\n");
    } else {
        printf("test10 passed: Invalid brand not followed.\n");
    }

    int res2 = follow_brand(gina, "Durian"); // Valid brand
    int res3 = follow_brand(gina, "Durian"); // Duplicate
    if (res3 != -1) {
        printf("test10 failed: Duplicate brand followed (should return -1).\n");
    } else {
        printf("test10 passed: Duplicate brand not followed.\n");
    }

    // int res4 = follow_brand(NULL, "Fig"); // NULL user
    // if (res4 != -1) {
    //     printf("test10 failed: NULL user allowed to follow brand (should "
    //            "return -1).\n");
    // } else {
    //     printf("test10 passed: NULL user not allowed to follow brand.\n");
    // }

    // int res5 = follow_brand(gina, NULL); // NULL brand name
    // if (res5 != -1) {
    //     printf("test10 failed: NULL brand name allowed (should return
    //     -1).\n");
    // } else {
    //     printf("test10 passed: NULL brand name not allowed.\n");
    // }
}

void test11() {
    // Base case: User follows several brands, then unfollows one and checks the
    // result.
    allUsers = NULL;
    strcpy(brand_names[0], "Grape");
    strcpy(brand_names[1], "Honeydew");
    strcpy(brand_names[2], "Jackfruit");

    User *hannah = create_user("Hannah");
    follow_brand(hannah, "Grape");
    follow_brand(hannah, "Honeydew");
    follow_brand(hannah, "Jackfruit");

    int res1 = unfollow_brand(hannah, "Honeydew");
    bool stillHasGrape = in_brand_list(hannah->brands, "Grape");
    bool stillHasJackfruit = in_brand_list(hannah->brands, "Jackfruit");
    bool hasHoneydew = in_brand_list(hannah->brands, "Honeydew");

    // List should be Grape -> Jackfruit, Honeydew gone
    bool inOrder = false;
    if (hannah->brands != NULL &&
        strcmp(hannah->brands->brand_name, "Grape") == 0 &&
        hannah->brands->next != NULL &&
        strcmp(hannah->brands->next->brand_name, "Jackfruit") == 0 &&
        hannah->brands->next->next == NULL) {
        inOrder = true;
    }

    if (res1 != 0 || !stillHasGrape || !stillHasJackfruit || hasHoneydew ||
        !inOrder) {
        printf("test11 failed: Brand not unfollowed correctly, or list order "
               "incorrect.\n");
    } else {
        printf("test11 passed: Brand unfollowed correctly and list order "
               "preserved.\n");
    }
}

void test12() {
    // Edge cases:
    // 1. Unfollowing a brand not followed.
    // 2. Unfollowing a brand that doesn't exist.
    // 3. Unfollowing with NULL user or NULL brand.

    allUsers = NULL;
    strcpy(brand_names[0], "Kiwi");
    strcpy(brand_names[1], "Lime");
    strcpy(brand_names[2], "Mango");

    User *ian = create_user("Ian");
    follow_brand(ian, "Kiwi");

    int res1 = unfollow_brand(ian, "Lime"); // Not followed
    if (res1 != -1) {
        printf("test12 failed: Unfollowing brand not followed did not return "
               "-1.\n");
    } else {
        printf("test12 passed: Unfollowing brand not followed returns -1.\n");
    }

    int res2 = unfollow_brand(ian, "Papaya"); // Invalid brand
    if (res2 != -1) {
        printf("test12 failed: Unfollowing invalid brand did not return -1.\n");
    } else {
        printf("test12 passed: Unfollowing invalid brand returns -1.\n");
    }

    // int res3 = unfollow_brand(NULL, "Kiwi"); // NULL user
    // if (res3 != -1) {
    //     printf("test12 failed: NULL user unfollow did not return -1.\n");
    // } else {
    //     printf("test12 passed: NULL user unfollow returns -1.\n");
    // }
    //
    // int res4 = unfollow_brand(ian, NULL); // NULL brand name
    // if (res4 != -1) {
    //     printf("test12 failed: NULL brand name unfollow did not return
    //     -1.\n");
    // } else {
    //     printf("test12 passed: NULL brand name unfollow returns -1.\n");
    // }
}

void test13() {
    // Base case: Two users, some overlapping friends.
    allUsers = NULL;
    User *alice = create_user("Alice");
    User *bob = create_user("Bob");
    User *carol = create_user("Carol");
    User *dan = create_user("Dan");
    User *eve = create_user("Eve");

    add_friend(alice, carol);
    add_friend(alice, dan);
    add_friend(alice, eve);

    add_friend(bob, dan);
    add_friend(bob, eve);

    // Alice and Bob both have Dan and Eve as friends
    int mutual = get_mutual_friends(alice, bob);
    if (mutual != 2) {
        printf("test13 failed: Expected 2 mutual friends, got %d.\n", mutual);
    } else {
        printf("test13 passed: Correct number of mutual friends.\n");
    }
}

void test14() {
    // Edge cases:
    // 1. No mutual friends.
    // 2. Self as mutual friend (should not count).
    // 3. One or both users have no friends.

    allUsers = NULL;
    User *fred = create_user("Fred");
    User *gina = create_user("Gina");
    User *hugo = create_user("Hugo");

    add_friend(fred, hugo); // Fred's friend: Hugo
    // Gina has no friends

    int mutual1 = get_mutual_friends(fred, gina); // No mutual friends
    if (mutual1 != 0) {
        printf("test14 failed: Expected 0 mutual friends, got %d.\n", mutual1);
    } else {
        printf("test14 passed: No mutual friends handled correctly.\n");
    }

    int mutual2 = get_mutual_friends(fred, fred); // Self
    if (mutual2 != 1) { // Depending on your logic, this might be 1 if you allow
                        // self-friend
        printf("test14 warning: Self-friend case, got %d "
               "(implementation-dependent).\n",
               mutual2);
    } else {
        printf("test14 passed: Self-friend mutual friend handled.\n");
    }

    int mutual3 = get_mutual_friends(gina, fred); // Gina has no friends
    if (mutual3 != 0) {
        printf("test14 failed: Expected 0 mutual friends (one user has no "
               "friends), got %d.\n",
               mutual3);
    } else {
        printf("test14 passed: No friends edge case handled correctly.\n");
    }
}

void test15() {
    // Base case: Linear connection A <-> B <-> C <-> D, test degrees between
    // endpoints and neighbors
    allUsers = NULL;
    User *a = create_user("A");
    User *b = create_user("B");
    User *c = create_user("C");
    User *d = create_user("D");

    add_friend(a, b);
    add_friend(b, c);
    add_friend(c, d);

    // print_friend_list(allUsers);

    // printf("friends added correctly\n");

    int ab = get_degrees_of_connection(a, b); // Direct friends
    int ac = get_degrees_of_connection(a, c); // A->B->C
    int ad = get_degrees_of_connection(a, d); // A->B->C->D

    if (ab != 1 || ac != 2 || ad != 3) {
        printf("test15 failed: Degrees incorrect (got %d %d %d, expected 1 2 "
               "3).\n",
               ab, ac, ad);
    } else {
        printf("test15 passed: Linear degrees computed correctly.\n");
    }
}

void test16() {
    // Edge cases: Disconnected users, self, two paths of different lengths, not
    // friends at all
    allUsers = NULL;
    User *e = create_user("E");
    User *f = create_user("F");
    User *g = create_user("G");
    User *h = create_user("H");
    User *i = create_user("I");

    // E <-> F, G <-> H
    add_friend(e, f);
    add_friend(g, h);

    int ef = get_degrees_of_connection(e, f);
    int eg = get_degrees_of_connection(e, g);
    int ee = get_degrees_of_connection(e, e); // Self

    if (ef != 1) {
        printf("test16 failed: Degree between direct friends (E,F) should be "
               "1, got %d.\n",
               ef);
    } else if (eg != -1) {
        printf("test16 failed: Degree between disconnected users (E,G) should "
               "be -1, got %d.\n",
               eg);
    } else if (ee != 0) {
        printf("test16 failed: Degree to self (E,E) should be 0, got %d.\n",
               ee);
    } else {
        printf(
            "test16 passed: Disconnected, self, and direct cases handled.\n");
    }

    // Multiple paths: I <-> F and I <-> H, F <-> G
    add_friend(i, f);
    add_friend(i, h);
    add_friend(f, g);
    int ih = get_degrees_of_connection(i, h); // Direct friend (I <-> H): 1
    int ig = get_degrees_of_connection(i, g); // I->F->G: 2

    if (ih != 1 || ig != 2) {
        printf("test16 failed: Multiple paths handled incorrectly (ih=%d, "
               "ig=%d).\n",
               ih, ig);
    } else {
        printf("test16 passed: Multiple path degrees computed correctly.\n");
    }
}

void test17() {
    // Extra tests: Cycles, all users connected, unreachable user
    allUsers = NULL;
    User *u1 = create_user("U1");
    User *u2 = create_user("U2");
    User *u3 = create_user("U3");
    User *u4 = create_user("U4");
    User *u5 = create_user("U5");

    // Create a cycle: U1 <-> U2 <-> U3 <-> U4 <-> U1
    add_friend(u1, u2);
    add_friend(u2, u3);
    add_friend(u3, u4);
    add_friend(u4, u1);

    // Unreachable user: U5

    int u1u3 = get_degrees_of_connection(u1, u3); // Should be 2
    int u3u1 = get_degrees_of_connection(u3, u1); // Should be 2
    int u1u5 = get_degrees_of_connection(u1, u5); // Should be -1 (unreachable)
    int u1u4 = get_degrees_of_connection(u1, u4); // should be 1
    int u4u1 = get_degrees_of_connection(u4, u1); // should be 1

    if (u1u3 != 2 || u3u1 != 2 || u1u5 != -1 || u1u4 != 1 || u4u1 != 1) {
        printf("test17 failed: Cycle and unreachable handled incorrectly "
               "(u1u3=%d, u3u1=%d, u1u5=%d, u1u4=%d, u4u1=%d).\n",
               u1u3, u3u1, u1u5, u1u4, u4u1);
    } else {
        printf(
            "test17 passed: Cycles and unreachable user handled correctly.\n");
    }

    // All users connected (chain): U1 <-> U2 <-> U3 <-> U4 <-> U5
    add_friend(u4, u5);
    int u2u5 = get_degrees_of_connection(u2, u5); // U2->U3->U4->U5 == 3
    if (u2u5 != 3) {
        printf("test17 failed: All users connected in chain, got %d instead of "
               "3.\n",
               u2u5);
    } else {
        printf("test17 passed: Chain of users computed degrees correctly.\n");
    }
}

// given test from quercus
void test18() {
    allUsers = NULL;
    User *a = create_user("A");
    User *b = create_user("B");
    User *c = create_user("C");
    User *d = create_user("D");
    User *e = create_user("E");
    User *f = create_user("F");
    User *g = create_user("G");

    add_friend(a, b);
    add_friend(b, c);
    add_friend(c, d);
    add_friend(d, f);
    add_friend(c, e);
    add_friend(e, a);
    add_friend(e, f);

    int af = get_degrees_of_connection(a, f);
    int aa = get_degrees_of_connection(a, a);
    int ab = get_degrees_of_connection(a, b);
    int ag = get_degrees_of_connection(a, g);

    // printf("%s\n", a->friends->next->user->friends->next->next->user->name);

    if (af != 2 || aa != 0 || ab != 1 || ag != -1) {
        printf("test18 failed: expected (2, 0, 1, -1), received (%d, %d, %d, "
               "%d)\n",
               af, aa, ab, ag);
    } else {
        printf("test18 passed\n");
    }
}

void test19() {
    // Base case: Mark two valid brands as similar and verify symmetry in the
    // matrix.
    strcpy(brand_names[0], "RedBull");
    strcpy(brand_names[1], "Monster");
    strcpy(brand_names[2], "Rockstar");
    for (int i = 0; i < MAT_SIZE; ++i)
        for (int j = 0; j < MAT_SIZE; ++j)
            brand_adjacency_matrix[i][j] = 0; // reset

    connect_similar_brands("RedBull", "Monster");

    int idxA = -1, idxB = -1;
    for (int i = 0; i < MAT_SIZE; ++i) {
        if (strcmp(brand_names[i], "RedBull") == 0)
            idxA = i;
        if (strcmp(brand_names[i], "Monster") == 0)
            idxB = i;
    }

    if (brand_adjacency_matrix[idxA][idxB] == 1 &&
        brand_adjacency_matrix[idxB][idxA] == 1) {
        printf("test19 passed: Brands marked similar symmetrically.\n");
    } else {
        printf("test19 failed: Brands not marked similar as expected.\n");
    }
}

void test20() {
    // Edge cases:
    // 1. Brand does not exist.
    // 2. Same brand (should not mark a brand similar to itself).
    // 3. One or both brand names are NULL.
    strcpy(brand_names[0], "Pepsi");
    strcpy(brand_names[1], "Coke");
    strcpy(brand_names[2], "Sprite");
    for (int i = 0; i < MAT_SIZE; ++i)
        for (int j = 0; j < MAT_SIZE; ++j)
            brand_adjacency_matrix[i][j] = 0; // reset

    // Brand does not exist
    connect_similar_brands("Pepsi", "Fanta");
    int idxP = 0, idxF = 1;
    // "Fanta" not in array, so nothing should change
    if (brand_adjacency_matrix[idxP][idxF] == 0 &&
        brand_adjacency_matrix[idxF][idxP] == 0) {
        printf("test20 passed: Non-existent brand handled (no change).\n");
    } else {
        printf("test20 failed: Non-existent brand should not change matrix.\n");
    }

    // // Same brand
    // connect_similar_brands("Pepsi", "Pepsi");
    // if (brand_adjacency_matrix[0][0] == 0) {
    //     printf("test20 passed: No brand is marked similar to itself.\n");
    // } else {
    //     printf(
    //         "test20 failed: Brand marked similar to itself (should not
    //         be).\n");
    // }
    //
    // // NULL brand name
    // connect_similar_brands(NULL, "Coke");
    // connect_similar_brands("Coke", NULL);
    // if (brand_adjacency_matrix[1][1] == 0) {
    //     printf("test20 passed: NULL brand name handled (no change).\n");
    // } else {
    //     printf("test20 failed: NULL brand name should not change matrix.\n");
    // }
}

void test21() {
    // Base case: Several users, clear mutual brand counts, test
    // ordering/tiebreakers
    allUsers = NULL;
    strcpy(brand_names[0], "Nike");
    strcpy(brand_names[1], "Adidas");
    strcpy(brand_names[2], "Puma");

    User *alex = create_user("Alex");
    User *ben = create_user("Ben");
    User *carl = create_user("Carl");
    User *dana = create_user("Dana");

    follow_brand(alex, "Nike");
    follow_brand(ben, "Nike");
    follow_brand(ben, "Adidas");
    follow_brand(carl, "Nike");
    follow_brand(carl, "Puma");
    follow_brand(dana, "Adidas");

    // Alex is only friends with Ben
    add_friend(alex, ben);

    // 1. Carl shares 1 brand ("Nike") with Alex; Dana shares 0; Ben is already
    // a friend (should be skipped)
    User *suggested1 = get_suggested_friend(alex);
    if (suggested1 == carl) {
        printf("test21.1 passed: Suggested friend with most mutual brands.\n");
    } else {
        printf("test21.1 failed: Expected Carl, got %s\n",
               suggested1 ? suggested1->name : "NULL");
    }

    // 2. If all others already friends, should return NULL
    add_friend(alex, carl);
    add_friend(alex, dana);
    User *suggested2 = get_suggested_friend(alex);
    if (suggested2 == NULL) {
        printf(
            "test21.2 passed: No suggestion when already friends with all.\n");
    } else {
        printf("test21.2 failed: Expected NULL, got %s\n", suggested2->name);
    }

    // 3. If tie in mutual brand count, reverse-alphabetical wins
    User *eva = create_user("Eva");
    follow_brand(eva, "Nike"); // now Eva and Carl both share 1 with Alex, Eva >
                               // Carl alphabetically
    // Remove previous friends for this scenario
    remove_friend(alex, ben);
    remove_friend(alex, carl);
    remove_friend(alex, dana);
    User *suggested3 = get_suggested_friend(alex);
    if (suggested3 == eva) {
        printf("test21.3 passed: Tie broken by reverse alphabetical order.\n");
    } else {
        printf("test21.3 failed: Expected Eva, got %s\n",
               suggested3 ? suggested3->name : "NULL");
    }

    //     // 4. No mutual brands: suggest the user that comes first in
    // reverse-alphabetical order (excluding self and friends)
    unfollow_brand(eva, "Nike");
    unfollow_brand(carl, "Nike");
    unfollow_brand(ben, "Nike");
    User *frank = create_user("Frank");
    User *grace = create_user("Grace");
    // Alex is not friends with Frank or Grace, neither share brands
    User *suggested4 = get_suggested_friend(alex);
    if (suggested4 == grace) {
        printf(
            "test21.4 passed: No mutuals, reverse-alphabetical tie-break.\n");
    } else {
        printf("test21.4 failed: Expected Grace, got %s\n",
               suggested4 ? suggested4->name : "NULL");
    }

    // 5. Only possible candidate is self, should never return self
    allUsers = NULL;
    alex = create_user("Alex");
    User *suggested5 = get_suggested_friend(alex);
    if (suggested5 == NULL) {
        printf("test21.5 passed: Never suggests self.\n");
    } else {
        printf("test21.5 failed: Expected NULL for self, got %s\n",
               suggested5->name);
    }

    // 6. No users at all
    allUsers = NULL;
    User *suggested6 = get_suggested_friend(alex); // alex is not in allUsers!
    if (suggested6 == NULL) {
        printf("test21.6 passed: No users to suggest from returns NULL.\n");
    } else {
        printf("test21.6 failed: Expected NULL for empty list, got %s\n",
               suggested6 ? suggested6->name : "NULL");
    }
}

void test22() {
    // Edge cases: NULL pointer, only one user, all friends, no brands, users
    // with the same number of mutual brands
    allUsers = NULL;
    strcpy(brand_names[0], "Apple");
    strcpy(brand_names[1], "Google");
    strcpy(brand_names[2], "Microsoft");

    User *harry = create_user("Harry");

    // 1. Only one user in the platform (self): should return NULL
    User *suggested1 = get_suggested_friend(harry);
    if (suggested1 == NULL) {
        printf("test22.1 passed: Only one user, returns NULL.\n");
    } else {
        printf("test22.1 failed: Expected NULL, got %s\n",
               suggested1 ? suggested1->name : "NULL");
    }

    // // 2. NULL user argument
    // User *suggested2 = get_suggested_friend(NULL);
    // if (suggested2 == NULL) {
    //     printf("test22.2 passed: NULL input returns NULL.\n");
    // } else {
    //     printf("test22.2 failed: Expected NULL for NULL input, got %s\n",
    //            suggested2 ? suggested2->name : "NULL");
    // }

    // printf("here!\n");

    // 3. Users exist, but none have any brands (should still suggest by
    // reverse-alphabetical order)
    User *isaac = create_user("Isaac");
    User *john = create_user("John");
    User *kim = create_user("Kim");
    // Remove all brands
    harry->brands = NULL;
    isaac->brands = NULL;
    john->brands = NULL;
    kim->brands = NULL;
    // Not friends yet, so Kim (reverse-alphabetically first) should be
    // suggested
    User *suggested3 = get_suggested_friend(harry);
    if (suggested3 == kim) {
        printf("test22.3 passed: No brands, tie-breaks by "
               "reverse-alphabetical.\n");
    } else {
        printf("test22.3 failed: Expected Kim, got %s\n",
               suggested3 ? suggested3->name : "NULL");
    }

    // 4. All candidates are friends, should return NULL
    add_friend(harry, isaac);
    add_friend(harry, john);
    add_friend(harry, kim);
    User *suggested4 = get_suggested_friend(harry);
    if (suggested4 == NULL) {
        printf("test22.4 passed: All users are friends, returns NULL.\n");
    } else {
        printf("test22.4 failed: Expected NULL, got %s\n",
               suggested4 ? suggested4->name : "NULL");
    }

    // 5. Multiple candidates, all same mutual brand count: reverse alphabetical
    allUsers = NULL;
    harry = create_user("Harry");
    isaac = create_user("Isaac");
    john = create_user("John");
    kim = create_user("Kim");
    follow_brand(isaac, "Apple");
    follow_brand(john, "Apple");
    follow_brand(kim, "Apple");
    // Harry follows Apple too, but no friends yet
    follow_brand(harry, "Apple");
    User *suggested5 = get_suggested_friend(harry);
    if (suggested5 == kim) {
        printf("test22.5 passed: Ties in mutual brands, reverse-alphabetical "
               "wins.\n");
    } else {
        printf("test22.5 failed: Expected Kim, got %s\n",
               suggested5 ? suggested5->name : "NULL");
    }

    // 6. Mutual brands but already friends, should skip friend and suggest next
    add_friend(harry, kim);
    User *suggested6 = get_suggested_friend(harry);
    if (suggested6 == john) {
        printf("test22.6 passed: Skips friend, suggests next by tie-break.\n");
    } else {
        printf("test22.6 failed: Expected John, got %s\n",
               suggested6 ? suggested6->name : "NULL");
    }
}

void test23() {
    // Base case: Add suggested friends up to n, verify friends list
    allUsers = NULL;
    strcpy(brand_names[0], "Cat");
    strcpy(brand_names[1], "Dog");
    strcpy(brand_names[2], "Rabbit");

    User *amy = create_user("Amy");
    User *bob = create_user("Bob");
    User *cathy = create_user("Cathy");
    User *dan = create_user("Dan");

    // Brand overlaps for suggestion logic
    follow_brand(amy, "Dog");
    follow_brand(bob, "Dog");
    follow_brand(cathy, "Dog");
    follow_brand(dan, "Rabbit");

    // At start, Amy has no friends
    int added = add_suggested_friends(amy, 2);
    // Should suggest Bob and Cathy (both share 'Dog'), tie-breaker: Cathy, then
    // Bob (if reverse-alphabetical)

    bool amyHasBob = in_friend_list(amy->friends, bob);
    bool amyHasCathy = in_friend_list(amy->friends, cathy);
    bool amyHasDan = in_friend_list(amy->friends, dan);

    if (added == 2 && amyHasBob && amyHasCathy && !amyHasDan) {
        printf("test23.1 passed: Correct suggested friends added (Bob & "
               "Cathy).\n");
    } else {
        printf("test23.1 failed: Did not add correct friends (added=%d, "
               "Bob=%d, Cathy=%d, Dan=%d).\n",
               added, amyHasBob, amyHasCathy, amyHasDan);
    }

    // print_friend_list(amy->friends);

    // Add more suggested friends than available candidates
    int added2 = add_suggested_friends(amy, 5); // Only Dan remains, then none

    // print_friend_list(amy->friends);
    if (added2 == 1 && in_friend_list(amy->friends, dan)) {
        printf("test23.2 passed: Only remaining candidate suggested, rest "
               "ignored.\n");
    } else {
        printf("test23.2 failed: Expected only Dan to be added as friend, "
               "added2=%d.\n",
               added2);
    }
}

void test24() {
    // Edge cases
    allUsers = NULL;
    strcpy(brand_names[0], "One");
    strcpy(brand_names[1], "Two");
    strcpy(brand_names[2], "Three");

    // 1. No other users to suggest
    User *emily = create_user("Emily");
    int res = add_suggested_friends(emily, 3);
    if (res == 0) {
        printf("test24.1 passed: No suggestions when alone.\n");
    } else {
        printf("test24.1 failed: Expected 0, got %d.\n", res);
    }

    // // 2. NULL user argument
    // int res2 = add_suggested_friends(NULL, 2);
    // if (res2 == 0) {
    //     printf("test24.2 passed: NULL user does nothing.\n");
    // } else {
    //     printf("test24.2 failed: NULL user returned %d.\n", res2);
    // }

    // 3. n == 0
    User *frank = create_user("Frank");
    User *gina = create_user("Gina");
    int res3 = add_suggested_friends(frank, 0);
    if (res3 == 0) {
        printf("test24.3 passed: n == 0 returns 0.\n");
    } else {
        printf("test24.3 failed: n == 0 returned %d.\n", res3);
    }

    // 4. Already friends with everyone else
    add_friend(frank, gina);
    add_friend(frank, emily);
    int res4 = add_suggested_friends(frank, 2);
    if (res4 == 0) {
        printf("test24.4 passed: No more suggestions when all are friends.\n");
    } else {
        printf("test24.4 failed: Already-friends returned %d.\n", res4);
    }

    // 5. If two users share no brands, order is reverse-alphabetical
    User *henry = create_user("Henry");
    frank->friends = NULL;
    gina->friends = NULL;
    int res5 = add_suggested_friends(frank, 2);
    // Gina > Henry in reverse-alphabetical
    if (res5 == 2 && in_friend_list(frank->friends, gina) &&
        in_friend_list(frank->friends, henry)) {
        printf("test24.5 passed: Reverse-alphabetical tie-break for no shared "
               "brands.\n");
    } else {
        printf("test24.5 failed: Tie-break failed, res5=%d.\n", res5);
    }
}

void test25() {
    // Base: User follows one brand, adjacency marks some brands as similar
    allUsers = NULL;
    strcpy(brand_names[0], "Apple");
    strcpy(brand_names[1], "Banana");
    strcpy(brand_names[2], "Cherry");
    // Reset adjacency
    for (int i = 0; i < MAT_SIZE; ++i)
        for (int j = 0; j < MAT_SIZE; ++j)
            brand_adjacency_matrix[i][j] = 0;

    // Make Banana and Cherry similar to Apple
    brand_adjacency_matrix[0][1] = 1; // Apple~Banana
    brand_adjacency_matrix[1][0] = 1;
    brand_adjacency_matrix[0][2] = 1; // Apple~Cherry
    brand_adjacency_matrix[2][0] = 1;

    User *amy = create_user("Amy");
    follow_brand(amy, "Apple");

    int res = follow_suggested_brands(amy, 2);
    // Banana and Cherry should be suggested; tie-breaker by
    // reverse-alphabetical, so Cherry first
    bool hasBanana = in_brand_list(amy->brands, "Banana");
    bool hasCherry = in_brand_list(amy->brands, "Cherry");
    if (res == 2 && hasBanana && hasCherry) {
        printf("test25.1 passed: Correct brands suggested and followed.\n");
    } else {
        printf("test25.1 failed: res=%d, Banana=%d, Cherry=%d\n", res,
               hasBanana, hasCherry);
    }

    // Try following more than available
    int res2 = follow_suggested_brands(amy, 5);
    if (res2 == 0) {
        printf("test25.2 passed: No new brands followed if all are already "
               "followed.\n");
    } else {
        printf("test25.2 failed: Expected 0, got %d\n", res2);
    }
}

void test26() {
    // Edge cases
    allUsers = NULL;
    strcpy(brand_names[0], "Dell");
    strcpy(brand_names[1], "Epson");
    strcpy(brand_names[2], "Fujitsu");
    for (int i = 0; i < MAT_SIZE; ++i)
        for (int j = 0; j < MAT_SIZE; ++j)
            brand_adjacency_matrix[i][j] = 0;

    User *bob = create_user("Bob");
    // No brands followed at all, no adjacency
    int res = follow_suggested_brands(bob, 2);
    // Should suggest reverse-alphabetically, Fujitsu then Epson
    bool hasFujitsu = in_brand_list(bob->brands, "Fujitsu");
    bool hasEpson = in_brand_list(bob->brands, "Epson");
    if (res == 2 && hasFujitsu && hasEpson) {
        printf("test26.1 passed: With no brands, follows in "
               "reverse-alphabetical order.\n");
    } else {
        printf("test26.1 failed: res=%d, Fujitsu=%d, Epson=%d\n", res,
               hasFujitsu, hasEpson);
    }

    // User already follows all brands
    follow_brand(bob, "Dell");
    int res2 = follow_suggested_brands(bob, 2);
    if (res2 == 0) {
        printf(
            "test26.2 passed: No more suggestions if user has all brands.\n");
    } else {
        printf("test26.2 failed: Expected 0, got %d\n", res2);
    }

    // NULL user
    // int res3 = follow_suggested_brands(NULL, 1);
    // if (res3 == 0) {
    //     printf("test26.3 passed: NULL user returns 0.\n");
    // } else {
    //     printf("test26.3 failed: NULL user got %d\n", res3);
    // }

    // n == 0
    int res4 = follow_suggested_brands(bob, 0);
    if (res4 == 0) {
        printf("test26.4 passed: n == 0 returns 0.\n");
    } else {
        printf("test26.4 failed: n == 0 got %d\n", res4);
    }
}

void test27() {
    // Stress: multiple brands, complex similarity graph, and ties
    allUsers = NULL;
    strcpy(brand_names[0], "Google");
    strcpy(brand_names[1], "HP");
    strcpy(brand_names[2], "IBM");
    for (int i = 0; i < MAT_SIZE; ++i)
        for (int j = 0; j < MAT_SIZE; ++j)
            brand_adjacency_matrix[i][j] = 0;

    // All brands similar to each other
    for (int i = 0; i < MAT_SIZE; ++i)
        for (int j = 0; j < MAT_SIZE; ++j)
            if (i != j)
                brand_adjacency_matrix[i][j] = 1;

    User *cathy = create_user("Cathy");
    follow_brand(cathy, "Google");

    // Now HP and IBM both have 1 similarity; IBM comes after HP in reverse
    // order
    int res = follow_suggested_brands(cathy, 1);
    bool hasIBM = in_brand_list(cathy->brands, "IBM");
    if (res == 1 && hasIBM) {
        printf(
            "test27.1 passed: Tie-break correct, IBM suggested before HP.\n");
    } else {
        printf("test27.1 failed: res=%d, IBM=%d\n", res, hasIBM);
    }

    // Now HP only one left, should be suggested next
    int res2 = follow_suggested_brands(cathy, 1);
    bool hasHP = in_brand_list(cathy->brands, "HP");
    if (res2 == 1 && hasHP) {
        printf("test27.2 passed: HP suggested after IBM.\n");
    } else {
        printf("test27.2 failed: res2=%d, HP=%d\n", res2, hasHP);
    }

    // Reset: Try n > available
    User *dana = create_user("Dana");
    int res3 = follow_suggested_brands(dana, 4); // Only 3 brands
    bool danaHasGoogle = in_brand_list(dana->brands, "Google");
    bool danaHasHP = in_brand_list(dana->brands, "HP");
    bool danaHasIBM = in_brand_list(dana->brands, "IBM");
    if (res3 == 3 && danaHasGoogle && danaHasHP && danaHasIBM) {
        printf("test27.3 passed: All brands suggested if n > available.\n");
    } else {
        printf("test27.3 failed: res3=%d, G=%d, H=%d, I=%d\n", res3,
               danaHasGoogle, danaHasHP, danaHasIBM);
    }

    // If brands are not similar at all, reverse-alphabetical order for all
    for (int i = 0; i < MAT_SIZE; ++i)
        for (int j = 0; j < MAT_SIZE; ++j)
            brand_adjacency_matrix[i][j] = 0;
    User *emily = create_user("Emily");
    int res4 = follow_suggested_brands(emily, 3);
    bool emilyHasGoogle = in_brand_list(emily->brands, "Google");
    bool emilyHasHP = in_brand_list(emily->brands, "HP");
    bool emilyHasIBM = in_brand_list(emily->brands, "IBM");
    if (res4 == 3 && emilyHasGoogle && emilyHasHP && emilyHasIBM) {
        printf("test27.4 passed: No similarity, reverse-alphabetical order.\n");
    } else {
        printf("test27.4 failed: res4=%d, G=%d, H=%d, I=%d\n", res4,
               emilyHasGoogle, emilyHasHP, emilyHasIBM);
    }
}

int main() {
    test1();
    test2();
    test3();
    test4();
    test5();
    test6();
    test7();
    test8();
    test9();
    test10();
    test11();
    test12();
    test13();
    test14();
    test15();
    test16();
    test17();
    test18();
    test19();
    test20();
    test21();
    test22();
    test23();
    test24();
    test25();
    test26();
    test27();

    return 0;
}
