#include "graph_machine.hpp"
#include <cassert>
#include <iostream>
#include <ostream>
#include <variant>
using std::cout;
using std::endl;
void test_I_combinator(){
  Arena arena;
  auto node_i = make_combinator(arena, NodeTag::I, false);
  auto node_x = make_atom(arena, NodeTag::INT, 42, true);
  auto node_app = make_app(arena, node_i, node_x);
  auto node_y = make_atom(arena, NodeTag::INT, 54, true);
  auto node_app_top = make_app(arena, node_app, node_y);
  auto& root = get_node(arena, node_app_top);
  assert(arena.nodes.size() == 5);

  Node* node =reduce(&root, arena);
  assert(node->left==node_x);
  
  // auto& node = get_node(arena, cursor.current);
  // assert(node_app_1 == cursor.current);
  // assert(node.left == node_x);
  // assert(node.right == node_y);
}

void test_I_at_root() {
  Arena arena;
  const auto i = make_combinator(arena, NodeTag::I);
  const auto x = make_atom(arena, NodeTag::INT, 42);
  const auto app = make_app(arena, i, x);
  auto *result = reduce(&get_node(arena, app), arena);
  assert(result == &get_node(arena, x));
}

void test_I_without_argument() {
  Arena arena;
  const auto i = make_combinator(arena, NodeTag::I);
  auto *root = &get_node(arena, i);
  auto *result = reduce(root, arena);
  assert(result == root);
}

void test_K_combinator() {
  Arena arena;
  const auto k = make_combinator(arena, NodeTag::K);
  const auto x = make_atom(arena, NodeTag::INT, 42);
  const auto y = make_atom(arena, NodeTag::INT, 54);
  const auto partial = make_app(arena, k, x);
  const auto full = make_app(arena, partial, y);
  auto &partial_node = get_node(arena, partial);
  assert(reduce(&partial_node, arena) == &partial_node);
  assert(partial_node.left == k && partial_node.right == x);
  assert(reduce(&get_node(arena, full), arena) == &get_node(arena, x));
}
int main(void) {
  cout << "Working wit SKI combinators" << endl;
  test_I_combinator();
  test_I_at_root();
  test_I_without_argument();
  test_K_combinator();
}
