#include "graph_machine.hpp"
#include <iostream>
#include <ostream>

NodeId make_atom(Arena &arena, NodeTag tag, NodeId data, bool is_right) {
  const NodeId id = arena.nodes.size();
  arena.nodes.push_back(
      Node{id, tag, no_node, no_node, no_node, data, is_right});
  return id;
}

NodeId make_combinator(Arena &arena, NodeTag tag, bool is_right) {
  const NodeId id = arena.nodes.size();
  arena.nodes.push_back(
      Node{id, tag, no_node, no_node, no_node, no_node, is_right});
  return id;
}

NodeId make_app(Arena &arena, NodeId left, NodeId right, bool is_right) {
  const NodeId id = arena.nodes.size();
  arena.nodes.push_back(
      Node{id, NodeTag::APP, left, right, no_node, {}, is_right});
  return id;
}

const Node &get_node(const Arena &arena, NodeId id) {
  return arena.nodes.at(id);
}

Node &get_node(Arena &arena, NodeId id) { return arena.nodes.at(id); }

void set_cursor(Cursor &cursor, NodeId id) { cursor.current = id; }

void move_left(Cursor &cursor, const Arena &arena) {
  const Node &node = get_node(arena, cursor.current);
  cursor.current = node.left;
}

void move_right(Cursor &cursor, const Arena &arena) {
  const Node &node = get_node(arena, cursor.current);
  cursor.current = node.right;
}

Node *reduce(Node *root, Arena &arena) {
  if (!root)
    return nullptr;
  Node *cur = root;
  auto parent = root->id;
  while (true) {
    while (cur->left >= 0) {
      Node &node = get_node(arena, cur->left);
      if (node.tag == NodeTag::APP) {
        node.back = parent;
        cur = &node;
        parent = node.id;
      } else if (node.tag == NodeTag::ATOM) {
        break;
      } else {
        node.back = parent;
        cur = &node;
        break;
      }
    }
    if (cur->tag == NodeTag::I) {
      NodeId parentId = cur->back;
      if (parentId == -1)
        break;
      auto &a1 = get_node(arena, parentId);
      if (a1.is_right)
        break;
      NodeId grand_parent = a1.back;
      if (grand_parent == -1) {
        root = &get_node(arena, a1.right);
        cur = root;
      } else {

        auto &a2 = get_node(arena, grand_parent);
        a2.left = a1.right;
        root = &a2;
        cur = &a2;
      }
    } else if (cur->tag == NodeTag::K) {
      NodeId parentId = cur->back;
      if (parentId == -1)
        break;
      auto &a1 = get_node(arena, parentId);
      if (a1.is_right)
        break;
      NodeId grand_parent = a1.back;
      if (grand_parent == -1)
        break;
      auto &a2 = get_node(arena, grand_parent);
      if (a2.is_right)
        break;
      auto &x = get_node(arena, a1.right);
      NodeId grand_grand_parent = a2.back;
      if (grand_grand_parent == -1) {
        root = &x;
        cur = root;
      } else {
        auto &a3 = get_node(arena, grand_grand_parent);
        a3.left = a1.right;
        root = &a3;
        cur = root;
      }
    } else if (cur->tag == NodeTag::S) {
      NodeId parentId = cur->back;
      if (parentId == -1)
        break;
      auto &a1 = get_node(arena, parentId);
      if (a1.is_right)
        break;
      NodeId grand_parent = a1.back;
      if (grand_parent == -1)
        break;
      auto &a2 = get_node(arena, grand_parent);
      if (a2.is_right)
        break;
      auto &x = get_node(arena, a1.right);
      auto& y = get_node(arena, a2.right);
      NodeId grand_grand_parent = a2.back;
      if(grand_grand_parent == -1) break;
      auto &a3 = get_node(arena, grand_grand_parent);
      if(a3.is_right) break;
      auto& z = get_node(arena, a3.right);
      a2.left = x.id;
      a2.right = z.id;
      a1.left = y.id;
      a1.right = z.id;
      a3.left = a2.id;
      a3.right = a1.id;
      NodeId grand_grand_grand_parent = a3.back;
      if(grand_grand_grand_parent == -1){
	root= &a3;
	cur = root;
      }else{
	auto &a4 = get_node(arena, grand_grand_grand_parent);
	root = &a4;
	cur = root;
      }
    }else{
      break;
    }
  }
  return root;
}
