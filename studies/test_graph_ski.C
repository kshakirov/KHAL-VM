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
void test_S_combinator() {
  Arena arena;
  const auto s = make_combinator(arena, NodeTag::S);
  const auto x = make_atom(arena, NodeTag::INT, 1);
  const auto y = make_atom(arena, NodeTag::INT, 2);
  const auto z = make_atom(arena, NodeTag::INT, 3);
  const auto w = make_atom(arena, NodeTag::INT, 4);
  const auto sx = make_app(arena, s, x);
  const auto sxy = make_app(arena, sx, y);
  const auto sxyz = make_app(arena, sxy, z);
  const auto top = make_app(arena, sxyz, w);

  auto &partial = get_node(arena, sxy);
  assert(reduce(&partial, arena) == &partial);
  assert(partial.left == sx && partial.right == y);

  auto *result = reduce(&get_node(arena, top), arena);
  assert(result == &get_node(arena, top));
  assert(result->left == sxyz && result->right == w);
  const auto &redex = get_node(arena, sxyz);
  const auto &xz = get_node(arena, redex.left);
  const auto &yz = get_node(arena, redex.right);
  assert(xz.left == x && xz.right == z);
  assert(yz.left == y && yz.right == z);
}

int main(void) {
  cout << "Working wit SKI combinators" << endl;
  test_I_combinator();
  test_I_at_root();
  test_I_without_argument();
  test_K_combinator();
  test_S_combinator();
}
