// Robert Jackson
// CSCI 232 Fall 2026
// Programming Assignment #8
// I declare that I am the author of this work, take full responsibility for it, and have disclosed any material external assistance.
// I used Claude (Anthropic) to help write these unit tests.
// I reviewed, tested, and verified them myself.

#ifndef UNITY_H
#define UNITY_H
#include "unity.h"
#endif

#include "code.hpp"
#include <cstdio>
#include <fstream>
#include <string>

// The sample tree used in many tests:  10 (left 5 (left 3, right 7), right 20)
// Build it with setRoot / addLeft / addRight.
// Temporary files: choose a file name, and remove it at the end with std::remove(name).

/// Builds the sample tree  10 (left 5 (left 3, right 7), right 20)  in 'tree'.
static void buildSample(BinaryTree &tree)
{
    TreeNode *root = tree.setRoot(10);
    TreeNode *five = tree.addLeft(root, 5);
    tree.addRight(root, 20);
    tree.addLeft(five, 3);
    tree.addRight(five, 7);
}

// ============================================================
// PART 1 Tests: text views
// ============================================================

/// Create an EMPTY BinaryTree.
/// Verify that formatSideways(), formatLevelOrder() and formatDfs() all return "".
void test_format_empty_tree_is_empty_string(void)
{
    BinaryTree tree;
    TEST_ASSERT_TRUE_MESSAGE(tree.formatSideways() == "", "formatSideways of an empty tree must be empty");
    TEST_ASSERT_TRUE_MESSAGE(tree.formatLevelOrder() == "", "formatLevelOrder of an empty tree must be empty");
    TEST_ASSERT_TRUE_MESSAGE(tree.formatDfs() == "", "formatDfs of an empty tree must be empty");
}

/// A tree with ONLY the root 42.
/// Verify formatSideways() returns "--> 42\n".
void test_format_sideways_single_node(void)
{
    BinaryTree tree;
    tree.setRoot(42);
    TEST_ASSERT_EQUAL_STRING("--> 42\n", tree.formatSideways().c_str());
}

/// Build the sample tree.
/// Verify formatLevelOrder() returns "10\n5 20\n3 7\n".
void test_format_level_order_levels(void)
{
    BinaryTree tree;
    buildSample(tree);
    TEST_ASSERT_EQUAL_STRING("10\n5 20\n3 7\n", tree.formatLevelOrder().c_str());
}

/// Build the sample tree.
/// Verify formatDfs() returns "10 5 3 7 20\n".
void test_format_dfs_preorder(void)
{
    BinaryTree tree;
    buildSample(tree);
    TEST_ASSERT_EQUAL_STRING("10 5 3 7 20\n", tree.formatDfs().c_str());
}

// ============================================================
// PART 2 Tests: binary files
// ============================================================

/// Build the sample tree. save() it to a file, then restore it with BinaryTree loaded(filename).
/// Verify loaded.size() is 5 and loaded.preorder() and loaded.inorder() equal those of the original.
/// Remove the file at the end.
void test_save_and_load_roundtrip(void)
{
    const std::string name = "ass08_test_roundtrip.bin";
    BinaryTree original;
    buildSample(original);
    original.save(name);
    BinaryTree loaded(name);
    std::remove(name.c_str());
    TEST_ASSERT_EQUAL_size_t(5, loaded.size());
    TEST_ASSERT_TRUE_MESSAGE(loaded.preorder() == original.preorder(), "preorder must match the original");
    TEST_ASSERT_TRUE_MESSAGE(loaded.inorder() == original.inorder(), "inorder must match the original");
}

/// Save an EMPTY tree and load it back.
/// Verify the loaded tree is empty() and its size() is 0. Remove the file.
void test_save_and_load_empty_tree(void)
{
    const std::string name = "ass08_test_empty.bin";
    BinaryTree original;
    original.save(name);
    BinaryTree loaded(name);
    std::remove(name.c_str());
    TEST_ASSERT_TRUE(loaded.empty());
    TEST_ASSERT_EQUAL_size_t(0, loaded.size());
}

/// Try to construct a BinaryTree from a file that does not exist.
/// Verify that TreeFileError is thrown (use try / catch and a bool flag).
void test_load_missing_file_throws(void)
{
    bool thrown = false;
    try
    {
        BinaryTree tree("ass08_this_file_does_not_exist.bin");
    }
    catch (const TreeFileError &)
    {
        thrown = true;
    }
    TEST_ASSERT_TRUE_MESSAGE(thrown, "a missing file must throw TreeFileError");
}

/// Create a file with std::ofstream (binary) that holds the 4 bytes "XXXX", then a std::int32_t 0
/// and a 0 byte (use write(), not <<). Try to construct a BinaryTree from it.
/// Verify that TreeFileError is thrown. Remove the file.
void test_load_wrong_magic_throws(void)
{
    const std::string name = "ass08_test_wrong_magic.bin";
    {
        std::ofstream out(name, std::ios::binary);
        const char         magic[4] = {'X', 'X', 'X', 'X'};
        const std::int32_t zero     = 0;
        const char         marker   = 0;
        out.write(magic, sizeof magic);
        out.write(reinterpret_cast<const char *>(&zero), sizeof zero);
        out.write(&marker, sizeof marker);
    }
    bool thrown = false;
    try
    {
        BinaryTree tree(name);
    }
    catch (const TreeFileError &)
    {
        thrown = true;
    }
    std::remove(name.c_str());
    TEST_ASSERT_TRUE_MESSAGE(thrown, "a file with the wrong magic number must throw TreeFileError");
}
