package ds

import "errors"

type Array struct {
	data []int
}

func NewArray() *Array {
	return &Array{data: make([]int, 0)}
}

func (a *Array) IsEmpty() bool { return len(a.data) == 0 }
func (a *Array) Size() int     { return len(a.data) }

func (a *Array) AddToEnd(v int) {
	a.data = append(a.data, v)
}

func (a *Array) AddToIndex(idx int, v int) error {
	if idx < 0 || idx > len(a.data) {
		return errors.New("index out of range")
	}
	a.data = append(a.data, 0)
	copy(a.data[idx+1:], a.data[idx:])
	a.data[idx] = v
	return nil
}

func (a *Array) DeleteAtIndex(idx int) error {
	if idx < 0 || idx >= len(a.data) {
		return errors.New("index out of range")
	}
	copy(a.data[idx:], a.data[idx+1:])
	a.data = a.data[:len(a.data)-1]
	return nil
}

func (a *Array) Replace(idx int, v int) error {
	if idx < 0 || idx >= len(a.data) {
		return errors.New("index out of range")
	}
	a.data[idx] = v
	return nil
}

func (a *Array) Get(idx int) (int, error) {
	if idx < 0 || idx >= len(a.data) {
		return 0, errors.New("index out of range")
	}
	return a.data[idx], nil
}

func (a *Array) Clear() {
	a.data = a.data[:0]
}

func (a *Array) ToSlice() []int {
	out := make([]int, len(a.data))
	copy(out, a.data)
	return out
}

func (a *Array) FromSlice(vals []int) {
	a.data = append([]int(nil), vals...)
}
