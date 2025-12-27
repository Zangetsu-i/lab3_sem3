package ds

import (
    "path/filepath"
    "testing"
    "github.com/stretchr/testify/assert"
)

func TestQueue_All(t *testing.T) {
	q := NewQueue()
	assert.True(t, q.IsEmpty())
	_, ok := q.Dequeue()
	assert.False(t, ok)
	_, ok = q.Peek()
	assert.False(t, ok)
	assert.False(t, q.Search(1))

	q.Enqueue(10)
	q.Enqueue(20)
	q.Enqueue(30)
	assert.Equal(t, 3, q.Size())
	assert.True(t, q.Search(20))

	v, ok := q.Peek()
	assert.True(t, ok)
	assert.Equal(t, 10, v)

	v, ok = q.Dequeue()
	assert.True(t, ok)
	assert.Equal(t, 10, v)

	q.FromSlice([]int{1, 2, 3})
	assert.Equal(t, []int{1, 2, 3}, q.ToSlice())

	q.Clear()
	assert.True(t, q.IsEmpty())
}
func TestQueue_Serialization(t *testing.T) {
	tmp := t.TempDir()
	q := NewQueue()
	q.FromSlice([]int{10, 20, 30})

	orig := q.ToSlice()

	binPath := filepath.Join(tmp, "queue.gob")
	assert.NoError(t, SaveBinary(binPath, orig))
	var binVals []int
	assert.NoError(t, LoadBinary(binPath, &binVals))
	q2 := NewQueue()
	q2.FromSlice(binVals)
	assert.Equal(t, orig, q2.ToSlice())

	txtPath := filepath.Join(tmp, "queue.json")
	assert.NoError(t, SaveText(txtPath, orig))
	var txtVals []int
	assert.NoError(t, LoadText(txtPath, &txtVals))
	q3 := NewQueue()
	q3.FromSlice(txtVals)
	assert.Equal(t, orig, q3.ToSlice())
}
