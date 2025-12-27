package ds

type Queue struct {
	data []int
}

func NewQueue() *Queue { return &Queue{data: make([]int, 0)} }

func (q *Queue) IsEmpty() bool { return len(q.data) == 0 }
func (q *Queue) Size() int     { return len(q.data) }

func (q *Queue) Enqueue(v int) { q.data = append(q.data, v) }

func (q *Queue) Dequeue() (int, bool) {
	if len(q.data) == 0 {
		return 0, false
	}
	v := q.data[0]
	q.data = q.data[1:]
	return v, true
}

func (q *Queue) Peek() (int, bool) {
	if len(q.data) == 0 {
		return 0, false
	}
	return q.data[0], true
}

func (q *Queue) Search(v int) bool {
	for _, x := range q.data {
		if x == v {
			return true
		}
	}
	return false
}

func (q *Queue) Clear() { q.data = q.data[:0] }

func (q *Queue) ToSlice() []int {
	out := make([]int, len(q.data))
	copy(out, q.data)
	return out
}

func (q *Queue) FromSlice(vals []int) {
	q.data = append([]int(nil), vals...)
}