package ds

type Stack struct {
	data []int
}

func NewStack() *Stack { return &Stack{data: make([]int, 0)} }

func (s *Stack) IsEmpty() bool { return len(s.data) == 0 }
func (s *Stack) Size() int     { return len(s.data) }

func (s *Stack) Push(v int) { s.data = append(s.data, v) }

func (s *Stack) Pop() (int, bool) {
	n := len(s.data)
	if n == 0 {
		return 0, false
	}
	v := s.data[n-1]
	s.data = s.data[:n-1]
	return v, true
}

func (s *Stack) Peek() (int, bool) {
	n := len(s.data)
	if n == 0 {
		return 0, false
	}
	return s.data[n-1], true
}

func (s *Stack) Clear() { s.data = s.data[:0] }

func (s *Stack) ToSlice() []int {
	out := make([]int, len(s.data))
	copy(out, s.data)
	return out
}

func (s *Stack) FromSlice(vals []int) {
	s.data = append([]int(nil), vals...)
}