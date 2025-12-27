package ds

type SListNode struct {
	Value int
	next  *SListNode
}

type SList struct {
	head *SListNode
	size int
}

func NewSList() *SList { return &SList{} }

func (l *SList) IsEmpty() bool { return l.size == 0 }
func (l *SList) Size() int     { return l.size }

func (l *SList) AddFront(v int) {
	l.head = &SListNode{Value: v, next: l.head}
	l.size++
}

func (l *SList) AddBack(v int) {
	n := &SListNode{Value: v}
	if l.head == nil {
		l.head = n
		l.size++
		return
	}
	cur := l.head
	for cur.next != nil {
		cur = cur.next
	}
	cur.next = n
	l.size++
}

func (l *SList) AddAfter(after, v int) bool {
	for cur := l.head; cur != nil; cur = cur.next {
		if cur.Value == after {
			cur.next = &SListNode{Value: v, next: cur.next}
			l.size++
			return true
		}
	}
	return false
}

func (l *SList) DeleteFront() bool {
	if l.head == nil {
		return false
	}
	l.head = l.head.next
	l.size--
	return true
}

func (l *SList) DeleteValue(v int) bool {
	if l.head == nil {
		return false
	}
	if l.head.Value == v {
		return l.DeleteFront()
	}
	prev := l.head
	for cur := l.head.next; cur != nil; cur = cur.next {
		if cur.Value == v {
			prev.next = cur.next
			l.size--
			return true
		}
		prev = cur
	}
	return false
}

func (l *SList) Search(v int) bool {
	for cur := l.head; cur != nil; cur = cur.next {
		if cur.Value == v {
			return true
		}
	}
	return false
}

func (l *SList) Clear() {
	l.head = nil
	l.size = 0
}

func (l *SList) ToSlice() []int {
	out := make([]int, 0, l.size)
	for cur := l.head; cur != nil; cur = cur.next {
		out = append(out, cur.Value)
	}
	return out
}

func (l *SList) FromSlice(vals []int) {
	l.Clear()
	for _, v := range vals {
		l.AddBack(v)
	}
}