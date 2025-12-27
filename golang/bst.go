package ds

type BSTNode struct {
	Value int
	left  *BSTNode
	right *BSTNode
}

type BST struct {
	root *BSTNode
	size int
}

func NewBST() *BST { return &BST{} }

func (t *BST) IsEmpty() bool { return t.size == 0 }
func (t *BST) Size() int     { return t.size }

func (t *BST) Insert(v int) bool {
	if t.root == nil {
		t.root = &BSTNode{Value: v}
		t.size = 1
		return true
	}
	cur := t.root
	for {
		if v == cur.Value {
			return false
		}
		if v < cur.Value {
			if cur.left == nil {
				cur.left = &BSTNode{Value: v}
				t.size++
				return true
			}
			cur = cur.left
		} else {
			if cur.right == nil {
				cur.right = &BSTNode{Value: v}
				t.size++
				return true
			}
			cur = cur.right
		}
	}
}

func (t *BST) Search(v int) bool {
	cur := t.root
	for cur != nil {
		if v == cur.Value {
			return true
		}
		if v < cur.Value {
			cur = cur.left
		} else {
			cur = cur.right
		}
	}
	return false
}

func (t *BST) Remove(v int) bool {
	var removed bool
	t.root, removed = removeRec(t.root, v)
	if removed {
		t.size--
	}
	return removed
}

func removeRec(n *BSTNode, v int) (*BSTNode, bool) {
	if n == nil {
		return nil, false
	}
	if v < n.Value {
		var ok bool
		n.left, ok = removeRec(n.left, v)
		return n, ok
	}
	if v > n.Value {
		var ok bool
		n.right, ok = removeRec(n.right, v)
		return n, ok
	}

	if n.left == nil && n.right == nil {
		return nil, true
	}
	if n.left == nil {
		return n.right, true
	}
	if n.right == nil {
		return n.left, true
	}

	succ := n.right
	for succ.left != nil {
		succ = succ.left
	}
	n.Value = succ.Value
	var ok bool
	n.right, ok = removeRec(n.right, succ.Value)
	return n, ok
}

func (t *BST) Clear() {
	t.root = nil
	t.size = 0
}

func (t *BST) InOrder() []int {
	out := make([]int, 0, t.size)
	var dfs func(*BSTNode)
	dfs = func(n *BSTNode) {
		if n == nil {
			return
		}
		dfs(n.left)
		out = append(out, n.Value)
		dfs(n.right)
	}
	dfs(t.root)
	return out
}

func (t *BST) FromSlice(vals []int) {
	t.Clear()
	for _, v := range vals {
		t.Insert(v)
	}
}