package ds

import (
    "path/filepath"
    "testing"
    "github.com/stretchr/testify/assert"
)

func TestStack_All(t *testing.T) {
	s := NewStack()
	assert.True(t, s.IsEmpty())
	_, ok := s.Pop()
	assert.False(t, ok)
	_, ok = s.Peek()
	assert.False(t, ok)

	s.Push(10)
	s.Push(20)
	s.Push(30)
	assert.Equal(t, 3, s.Size())

	v, ok := s.Peek()
	assert.True(t, ok)
	assert.Equal(t, 30, v)

	v, ok = s.Pop()
	assert.True(t, ok)
	assert.Equal(t, 30, v)

	s.FromSlice([]int{1, 2, 3})
	assert.Equal(t, []int{1, 2, 3}, s.ToSlice())

	s.Clear()
	assert.True(t, s.IsEmpty())
}

func TestStack_Serialization(t *testing.T) {
	tmp := t.TempDir()
	s := NewStack()
	s.FromSlice([]int{10, 20, 30})

	orig := s.ToSlice()

	binPath := filepath.Join(tmp, "stack.gob")
	assert.NoError(t, SaveBinary(binPath, orig))
	var binVals []int
	assert.NoError(t, LoadBinary(binPath, &binVals))
	s2 := NewStack()
	s2.FromSlice(binVals)
	assert.Equal(t, orig, s2.ToSlice())

	txtPath := filepath.Join(tmp, "stack.json")
	assert.NoError(t, SaveText(txtPath, orig))
	var txtVals []int
	assert.NoError(t, LoadText(txtPath, &txtVals))
	s3 := NewStack()
	s3.FromSlice(txtVals)
	assert.Equal(t, orig, s3.ToSlice())
}

