#include "network.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>

// TASK 1
static char *copy_string(const char *s) {
    if (!s) {
        return nullptr;
    }
    size_t n = std::strlen(s);
    char *out = new char[n + 1];
    if (!out) {
        return nullptr;
    }
    std::strcpy(out, s);
    return out;
}

static inline void destroy_post(Post const *node) {
    if (!node) {
        return;
    }
    delete[] node->user;
    delete[] node->text;
    delete node;
}

// TASK 3
static std::uint64_t get_current_time() {
    static std::uint64_t current_time = 0;
    return current_time++;
}

// TASK 1
Post *create_post(char const *user, char const *text, Post *head) {
    Post *new_post = new Post{};
    if (!new_post) {
        return nullptr;
    }

    new_post->user = copy_string(user);
    new_post->text = copy_string(text);
    if ((user && !new_post->user) || (text && !new_post->text)) {
        destroy_post(new_post);
        return nullptr;
    }

    new_post->created_time = get_current_time();
    new_post->likes = 0;
    new_post->previous = head;
    return new_post;
}

void destroy_posts(Post const *head) {
    const Post *it = head;
    while (it) {
        const Post *prev = it->previous;
        destroy_post(it);
        it = prev;
    }
}

Post *previous(Post const *post) {
    if (!post) {
        return nullptr;
    }
    return post->previous;
}

char const *get_user(Post const *post) {
    if (!post) {
        return nullptr;
    }
    return post->user;
}

char const *get_text(Post const *post) {
    if (!post) {
        return nullptr;
    }
    return post->text;
}

// TASK 2
Post *remove_by_content(Post *head, char const *content) {
    if (!content || !*content) {
        return head;
    }

    Post *new_head = nullptr;
    Post *right = nullptr;

    for (Post *cur = head; cur != nullptr;) {
        Post *left = cur->previous;
        const char *text = get_text(cur);
        if (std::strstr(text, content)) {
            destroy_post(cur);
            if (right) {
                right->previous = left;
            }
        } else {
            if (!new_head) {
                new_head = cur;
            }
            right = cur;
        }
        cur = left;
    }

    return new_head;
}

// TASK 3
std::uint64_t timestamp(Post const *post) {
    assert(post != nullptr);
    return post->created_time;
}

Post *merge(Post *head_1, Post *head_2) {
    if (!head_1) {
        return head_2;
    }
    if (!head_2) {
        return head_1;
    }

    Post *new_head = head_1;
    if (timestamp(head_1) < timestamp(head_2)) {
        new_head = head_2;
        head_2 = head_2->previous;
    } else {
        head_1 = head_1->previous;
    }
    Post *cur = new_head;

    while (head_1 && head_2) {
        cur->previous = head_1;
        if (timestamp(head_1) < timestamp(head_2)) {
            cur->previous = head_2;
            head_2 = head_2->previous;
        } else {
            head_1 = head_1->previous;
        }
        cur = cur->previous;
    }

    cur->previous = head_1 ? head_1 : head_2;
    return new_head;
}

// TASK 4
void set_text(Post *post, char const *new_text) {
    if (!post) {
        return;
    }
    char *replacement = copy_string(new_text);
    if (!replacement && new_text) {
        return;
    }
    delete[] post->text;
    post->text = replacement;
}

// TASK 5
void replace_with_stars(Post *post, char const *pattern) {
    if (!pattern || !*pattern) {
        return;
    }
    size_t pattern_length = std::strlen(pattern);
    for (Post *it = post; it != nullptr; it = it->previous) {
        char *text = it->text;
        if (!text) {
            continue;
        }
        char *p = text;
        while (true) {
            char *pos = std::strstr(p, pattern);
            if (!pos) {
                break;
            }
            for (size_t i = 0; i < pattern_length; ++i) {
                pos[i] = '*';
            }
            p = pos + pattern_length;
        }
    }
}

// TASK 6
static inline bool compare_timestamps(Post *a, Post *b) {
    return timestamp(a) > timestamp(b);
}

static inline bool compare_likes(Post *a, Post *b) {
    if (a->likes != b->likes) {
        return a->likes > b->likes;
    }
    return compare_timestamps(a, b);
}

static Post *split_in_half(Post *head) {
    if (!head || !head->previous) {
        return nullptr;
    }
    // use the two pointers method
    Post *slow = head;
    Post *fast = head->previous;
    while (fast && fast->previous) {
        slow = slow->previous;
        fast = fast->previous->previous;
    }
    Post *second = slow->previous;
    slow->previous = nullptr;
    return second;
}

static void take_post(Post *&post, Post *&head, Post *&tail) {
    if (!head) {
        head = tail = post;
    } else {
        tail->previous = post;
        tail = post;
    }
    post = post->previous;
}

static Post *merge_sorted_lists(Post *a, Post *b,
                                bool (*compare)(Post *, Post *)) {
    if (!a) {
        return b;
    }
    if (!b) {
        return a;
    }
    Post *head = nullptr;
    Post *tail = nullptr;
    while (a && b) {
        if (compare(a, b)) {
            take_post(a, head, tail);
        } else {
            take_post(b, head, tail);
        }
    }
    tail->previous = a ? a : b;
    return head;
}

static Post *merge_sort(Post *head, bool (*compare)(Post *, Post *)) {
    if (!head || !head->previous) {
        return head;
    }
    Post *second = split_in_half(head);
    Post *left = merge_sort(head, compare);
    Post *right = merge_sort(second, compare);
    return merge_sorted_lists(left, right, compare);
}

void like_post(Post *post) {
    if (!post) {
        return;
    }
    post->likes += 1;
}

std::size_t get_likes(Post *post) {
    if (!post) {
        return 0;
    }
    return post->likes;
}

Post *sort_by_timestamp(Post *post) {
    if (!post) {
        return nullptr;
    }
    return merge_sort(post, &compare_timestamps);
}

Post *sort_by_likes(Post *post) {
    if (!post) {
        return nullptr;
    }
    return merge_sort(post, &compare_likes);
}
