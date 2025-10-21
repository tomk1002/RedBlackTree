#include "rbtree.h"

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>


rbtree *new_rbtree(void) {
  rbtree *p = calloc(1, sizeof(rbtree));
  // TODO: initialize struct if needed
  // Define NIL
  node_t *nil = calloc(1, sizeof(node_t));
  nil->color = RBTREE_BLACK;
  nil->left = nil;
  nil->right = nil;
  nil->parent = nil;
  
  p->root = nil;
  p->nil = nil;

  return p;
}

void rotate_left(rbtree *tree, node_t *node) {
    node_t *y = node->right;            // 기존 right child 저장

    node->right = y->left;              // subtree 떼어주기
    if (y->left != tree->nil)
        y->left->parent = node;

    y->parent = node->parent;           // 할아버지랑 족보 정리
    if (node->parent == tree->nil)
        tree->root = y;
    else if (node == node->parent->left)
        node->parent->left = y;
    else
        node->parent->right = y;

    y->left = node;                     // 자리 바꾸기
    node->parent = y;
}

void rotate_right(rbtree *tree, node_t *node) {
	node_t *y = node->left;

	node->left = y->right;
	if (y->right != tree->nil)
		y->right->parent = node;

	y->parent = node->parent;
	if (node->parent == tree->nil)
		tree->root = y;
	else if (node == node->parent->left)
		node->parent->left = y;
	else
		node-> parent->right = y;

	y->right = node;
	node->parent = y;
}


void fixup(rbtree *tree, node_t *child) {
	node_t *cur = child;
	
	while (cur->parent->color == RBTREE_RED) {
    node_t *parent = cur->parent;
    node_t *grandparent = parent->parent;
    bool parent_is_left = (parent == grandparent->left);
    node_t *uncle = parent_is_left ? grandparent->right : grandparent->left;

		// CASE 1: Both Parent & uncle == RED
		if (uncle->color == RBTREE_RED) {
			grandparent->color = RBTREE_RED;
			uncle->color = RBTREE_BLACK;
			parent->color = RBTREE_BLACK;
			cur = grandparent;

		} else { 
				// CASE 2: Uncle = BLACK, FOLDED ==> FIX TO CASE 3
				if (cur == (parent_is_left ? parent->right : parent->left)) {
					cur = cur->parent;
					if (parent_is_left) {// CASE 2.1: 꺾인 방향 LR
						rotate_left(tree, cur);
					} else {
							rotate_right(tree, cur); // CASE 2.2: 꺾인 방향 RL
					}
						parent = cur->parent;
				}
				// CASE 3: Uncle = BLACK, STRAIGHT
				// CASE 2 fall-through
				parent->color = RBTREE_BLACK;
				grandparent->color = RBTREE_RED;
				
				if (parent_is_left)
					rotate_right(tree, grandparent); // CASE 3.1: Left Uncle == BLACK, node is left child
				else 
					rotate_left(tree, grandparent); // CASE 3.2: Left Uncle == BLACK, node is left child
		}
	}
	tree->root->color = RBTREE_BLACK;
}

node_t *rbtree_insert(rbtree *t, const key_t key) {

  // 일단 해당 key 값을 가지는 새로운 노드 생성
  node_t *new_node = calloc(1,sizeof(node_t));
  new_node->key = key;
  new_node->left = t->nil;
  new_node->right = t->nil;
  new_node->parent = t->nil;
  new_node->color = RBTREE_RED; // 기본 빨간색

	// CASE #1: 트리가 비어 있을 떄  ==> 새로운 노드 루트 설정 후 검은색 칠하기
  if (t->root == t->nil) { 
    new_node->color = RBTREE_BLACK;
    t->root = new_node;
    return new_node;
  }
	// CASE #2: 트리가 비어 있지 않을 때 - 일단 처음에 자리 찾기
  node_t *temp = t->root;
	while (temp != t->nil) {
	    new_node->parent = temp;
	    if (key < temp->key)
	        temp = temp->left;
	    else
	        temp = temp->right;
	}

	// 자리 찾았으면 부모랑 연결해주기
	if (key < new_node->parent->key)
	    new_node->parent->left = new_node;
	else
	    new_node->parent->right = new_node;

	fixup(t, new_node);
	return new_node;
}

node_t *rbtree_find(const rbtree *t, const key_t key) {
  // TODO: implement find
	node_t *temp = t->root;
  while (temp != t->nil) {
		if (key < (temp->key)) {
    	temp = temp->left;
	}
		else if (key > (temp->key)) { 
			temp = temp->right;
		}
		else break;
  }
	if (temp == t->nil) return NULL;
	return temp;
}

node_t *rbtree_min(const rbtree *t) {
	if (t->root == t->nil)
		return t->nil;
	node_t *temp = t->root;
  while (temp->left != t->nil) {
    	temp = temp->left;
	}
  return temp;
}

node_t *rbtree_max(const rbtree *t) {
	if (t->root == t->nil)
		return t->nil;
	node_t *temp = t->root;
  while (temp->right != t->nil) {
    	temp = temp->right;
	}
  return temp;
}

void remove_treenode(rbtree *tree, node_t **node) {
  if (*node != tree->nil)
	{
		remove_treenode(tree, &((*node)->left));
		remove_treenode(tree, &((*node)->right));
		free(*node);
	}
  // TODO: reclaim the tree nodes's memory
}

void delete_rbtree(rbtree *t) {
  remove_treenode(t, &(t->root));
  free(t->nil);
  free(t);
  // TODO: reclaim the tree nodes's memory
}
void remove_fixup(rbtree *t, node_t *x) {

	while (x != t->root && x->color == RBTREE_BLACK) {
		// identify if x is left child or right child
		// and identify brother according to parent 
		node_t *parent = x->parent;
		bool x_is_left_child  = (x == parent->left);
		node_t *brother = x_is_left_child ? parent->right : parent->left;

		// CASE A: is x left child - brother on right
		if (x_is_left_child) {
			//CASE A.1: brother w is red
			if (brother->color == RBTREE_RED) {
				brother->color = RBTREE_BLACK;
				parent->color = RBTREE_RED;
				rotate_left(t,parent);
				brother = parent->right;
			}
			// CASE A.2
			else { //CASE A.1: brother w is black
			// CASE A.2.1 - brother's entire family is BLACK
				if (brother->left->color == RBTREE_BLACK && brother->right->color == RBTREE_BLACK) {
					brother->color = RBTREE_RED;
					x = parent;
				}
				else { 
					// CASE A.2.2 - only brother's left child is RED
					// change color between child and brother + rotate right(brother
					if (brother->left->color == RBTREE_RED && brother->right->color == RBTREE_BLACK) {
						brother->left->color = RBTREE_BLACK;
						brother->color = RBTREE_RED;
						rotate_right(t,brother);
						brother = parent->right;
					}
					// CASE A.2.3 - only brother's right child is RED
					// brother first gives black to both child and turns red
					brother->color = parent->color;
					brother->right->color = RBTREE_BLACK;
					parent->color = RBTREE_BLACK;
					rotate_left(t,parent);
					x = t->root;
				}
			}
		}
		else { //CASE B: x is right child - brother on left
			//CASE B.1: brother w is red
			if (brother->color == RBTREE_RED) {
				brother->color = RBTREE_BLACK;
				parent->color = RBTREE_RED;
				rotate_right(t,parent);
				brother = parent->left;
			}
			// 
			else { // CASE B.2 brother is black
				// CASE B.2.1 brother's entire family is black
				if (brother->left->color == RBTREE_BLACK && brother->right->color == RBTREE_BLACK) {
					brother->color = RBTREE_RED;
					x = parent;
				} // 
				else { // at least one child is RED
				// CASE B.2.2 (Folded) brother's left child is red
					if (brother->right->color == RBTREE_RED) {
						brother->right->color = RBTREE_BLACK;
						brother->color = RBTREE_RED;
						rotate_left(t,brother);
						brother = parent->left;
					}
					// CASE B.2.3 (STRAIGHT)
					brother->color = parent->color;
					brother->left->color = RBTREE_BLACK;
					parent->color = RBTREE_BLACK;
					rotate_right(t,parent);
					x = t->root;
				}
			}
		}
	}
	x->color = RBTREE_BLACK;
}

void rb_transplant (rbtree *t, node_t *u, node_t *v) {
	if (u->parent == t->nil)
		t->root = v;
	else if (u == u->parent->left)
		u->parent->left = v;
	else 
		u->parent->right = v;

	v->parent = u->parent;
}

int rbtree_erase(rbtree *t, node_t *z) {
	if (t == NULL || z == t->nil) return 0;
	
	node_t *x; // fix-up 대상 node
	node_t *y = z;
	color_t y_original_color = y->color; 	// 기존 지우는 노드 색깔 확인

	// Case 1: 지워지는 노드의 자식이 하나인 경우
	if (z->left == t->nil) { // 오른쪽 자식만 있을 때
		x = z->right;
		rb_transplant(t, z, x);
	} else if (z->right == t->nil) { // 왼쪽 자식만 있을 때
		x = z->left;
		rb_transplant(t, z, x);
	// Case 2: 지워지는 노드에게 자식이 두 다 있을 때
	} else {
		// 후계자 찾기 -> 지워지는 노드 우측 subtree 최소 노드 찾기
		node_t *successor = z->right;
		while (successor->left != t->nil) {
			successor = successor->left;
		}
		y = successor; // 후계자 노드를 찾았으면
		// 지워지는 color == successor color
		y_original_color = y->color;
		x = y->right; // subtree 넘겨주기

		// successorr가 친자식일때 - 부모만 바꿔주기
		if (y != z->right) {
			rb_transplant(t,y,y->right);
			y->right = z->right;
			y->right->parent = y;
		} else 
			x->parent = y;
		// if (y->parent == z) {
		// 	if (x != t->nil)
		// 		x->parent = y;
		// }	
		// else { // 아니라면 일단 transplant 진행
		// 	rb_transplant(t, y, y->right);
		// 	y->right = z->right;
		// 	y->right->parent = y;
		// }
		// 해당 노드랑 자리 바꾸기
		rb_transplant(t,z,y);
		y->left = z->left;
		y->left->parent = y;
		y->color = z->color;
	}
	// fix-up only if removed color is black
	if (y_original_color == RBTREE_BLACK)
		remove_fixup(t,x);

	free(z);
  return 0;
}

void inorder_traverse(const rbtree *t, node_t *node, key_t *arr, size_t *idx, const size_t n) {
	if (node == t->nil) return;

	inorder_traverse(t, node->left, arr, idx, n);
	if (*idx < n) {
		arr[*idx] = node->key;
		(*idx)++;
	}
	inorder_traverse(t,node->right, arr, idx, n);
}

int rbtree_to_array(const rbtree *t, key_t *arr, const size_t n) {
	// INORDER TRAVERSE 중위순회 (BFS)작은거에서 큰 순으로
	if (t == NULL || t->root == t->nil) return 0;
	size_t idx = 0;
	inorder_traverse(t, t->root, arr, &idx, n);
	return idx;
}

// // A simple recursive printer
// void debug_print_node(rbtree *t, node_t *node, int indent, char side) {
//   if (node == t->nil) {
//     return;
//   }
//   char *color = (node->color == RBTREE_RED) ? "RED" : "BLACK";
//   for (int i = 0; i < indent; i++) {
//     printf("  ");
//   }
//   printf("%c: %d (%s)\n", side, node->key, color);
  
//   debug_print_node(t, node->left, indent + 1, 'L');
//   debug_print_node(t, node->right, indent + 1, 'R');
// }

// // A helper function to call from GDB
// void print_tree(const rbtree* t) {
//   print_tree_structure(t, t->root, "", 1, 0);
//   printf("\n");
// }
// void print_tree_structure(const rbtree *t, node_t *p, char *prefix, int is_last, int black_depth) {
//   /*         넓이 설정         */
//   /* width = 3 -> key = 0~999 */
//   int width = 3;
//   if (p == NULL || p == t->nil) return;
//   printf("%s", prefix);
//   char color_char = p->color == RBTREE_BLACK ? 'B' : 'R';
//   const char* color_start = (p->color == RBTREE_BLACK) ? "" : "\x1b[31m";
//   const char* color_end = (p->color == RBTREE_BLACK) ? "" : "\x1b[0m";
//   int has_left = (p->left != NULL && p->left != t->nil);
//   int has_right = (p->right != NULL && p->right != t->nil);
//   int is_leaf_path = (!has_left || !has_right);
//   black_depth += p->color;
//   if (strlen(prefix) == 0) {
//     printf("key: %s%*d | color: %c | parent: %*d | left: %*d | right: %*d%s",
//            color_start,
//            width, p->key,
//            color_char,
//            width, (p->parent == NULL || p->parent == t->nil) ? 0 : p->parent->key,
//            width, (p->left == NULL || p->left == t->nil) ? 0 : p->left->key,
//            width, (p->right == NULL || p->right == t->nil) ? 0 : p->right->key,
//            color_end);
//     if (is_leaf_path) {
//       printf(" | black depth: %3d", black_depth);
//     }
//     printf("\n");
//   } else {
//     printf("%s%skey: %*d | color: %c | parent: %*d | left: %*d | right: %*d",
//            color_start,
//            is_last ? "╚═ " : "╠═ ",
//            width, p->key,
//            color_char,
//            width, (p->parent == NULL || p->parent == t->nil) ? 0 : p->parent->key,
//            width, (p->left == NULL || p->left == t->nil) ? 0 : p->left->key,
//            width, (p->right == NULL || p->right == t->nil) ? 0 : p->right->key);
//     if (is_leaf_path) {
//       printf(" | black depth: %3d", black_depth);
//     }
//     printf("%s\n", color_end);
//   }
//   if (has_left || has_right) {
//     char new_prefix[200];
//     if (strlen(prefix) == 0) {
//       sprintf(new_prefix, "%s", is_last ? " " : "║");
//     } else {
//       sprintf(new_prefix, "%s%s", prefix, is_last ? "    " : "║   ");
//     }
//     if (has_left) {
//       print_tree_structure(t, p->left, new_prefix, !has_right, black_depth);
//     }
//     if (has_right) {
//       print_tree_structure(t, p->right, new_prefix, 1, black_depth);
//     }
//   }
// }










