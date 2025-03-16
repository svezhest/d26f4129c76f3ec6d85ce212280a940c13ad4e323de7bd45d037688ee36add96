#pragma once

#include <cstddef>
#include <cstdint>

// TASK 1
struct Post {
    char *user;
    char *text;
    Post *previous;
    // TASK 3
    std::uint64_t created_time;
    // TASK 6
    std::size_t likes;
};

Post *create_post(char const *user, char const *text, Post *head = nullptr);

void destroy_posts(Post const *head);

Post *previous(Post const *post);

char const *get_user(Post const *post);
char const *get_text(Post const *post);

// TASK 2
Post *remove_by_content(Post *head, char const *content);

// TASK 3
std::uint64_t timestamp(Post const *post);
Post *merge(Post *head_1, Post *head_2);

// TASK 4
void set_text(Post *post, char const *new_text);

// TASK 5
void replace_with_stars(Post *post, char const *pattern);

// TASK 6
void like_post(Post *post);
std::size_t get_likes(Post *post);
Post *sort_by_likes(Post *post);
Post *sort_by_timestamp(Post *post);
