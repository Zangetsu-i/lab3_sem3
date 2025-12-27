package ds

type ListNode struct {
	Value int
	prev  *ListNode
	next  *ListNode
}

type List struct {
	head *ListNode
	tail *ListNode
	size int
}

func NewList() *List { return &List{} }

func (l *List) IsEmpty() bool { return l.size == 0 }
func (l *List) Size() int     { return l.size }

func (l *List) AddFront(v int) {
	n := &ListNode{Value: v}
	if l.head == nil {
		l.head, l.tail = n, n
	} else {
		n.next = l.head
		l.head.prev = n
		l.head = n
	}
	l.size++
}

func (l *List) AddBack(v int) {
	n := &ListNode{Value: v}
	if l.tail == nil {
		l.head, l.tail = n, n
	} else {
		n.prev = l.tail
		l.tail.next = n
		l.tail = n
	}
	l.size++
}

func (l *List) AddBefore(before, v int) bool {
	for cur := l.head; cur != nil; cur = cur.next {
		if cur.Value == before {
			if cur == l.head {
				l.AddFront(v)
			} else {
				n := &ListNode{Value: v}
				n.prev = cur.prev
				n.next = cur
				cur.prev.next = n
				cur.prev = n
				l.size++
			}
			return true
		}
	}
	return false
}

func (l *List) AddAfter(after, v int) bool {
	for cur := l.head; cur != nil; cur = cur.next {
		if cur.Value == after {
			if cur == l.tail {
				l.AddBack(v)
			} else {
				n := &ListNode{Value: v}
				n.prev = cur
				n.next = cur.next
				cur.next.prev = n
				cur.next = n
				l.size++
			}
			return true
		}
	}
	return false
}

func (l *List) DeleteFront() bool {
	if l.head == nil {
		return false
	}
	if l.head == l.tail {
		l.head, l.tail = nil, nil
	} else {
		l.head = l.head.next
		l.head.prev = nil
	}
	l.size--
	return true
}

func (l *List) DeleteBack() bool {
	if l.tail == nil {
		return false
	}
	if l.head == l.tail {
		l.head, l.tail = nil, nil
	} else {
		l.tail = l.tail.prev
		l.tail.next = nil
	}
	l.size--
	return true
}

func (l *List) DeleteValue(v int) bool {
	for cur := l.head; cur != nil; cur = cur.next {
		if cur.Value != v {
			continue
		}
		switch {
		case cur == l.head:
			return l.DeleteFront()
		case cur == l.tail:
			return l.DeleteBack()
		default:
			cur.prev.next = cur.next
			cur.next.prev = cur.prev
			l.size--
			return true
		}
	}
	return false
}

func (l *List) Search(v int) bool {
	for cur := l.head; cur != nil; cur = cur.next {
		if cur.Value == v {
			return true
		}
	}
	return false
}

func (l *List) Clear() {
	l.head, l.tail = nil, nil
	l.size = 0
}

func (l *List) ToSlice() []int {
	out := make([]int, 0, l.size)
	for cur := l.head; cur != nil; cur = cur.next {
		out = append(out, cur.Value)
	}
	return out
}

func (l *List) FromSlice(vals []int) {
	l.Clear()
	for _, v := range vals {
		l.AddBack(v)
	}
}