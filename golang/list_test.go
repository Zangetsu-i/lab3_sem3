package ds

import (
    "path/filepath"
    "testing"
    "github.com/stretchr/testify/assert"
)

func TestList_All(t *testing.T) {
	l := NewList()
	assert.True(t, l.IsEmpty())
	assert.False(t, l.DeleteFront())
	assert.False(t, l.DeleteBack())
	assert.False(t, l.DeleteValue(1))
	assert.False(t, l.AddBefore(10, 1))
	assert.False(t, l.AddAfter(10, 1))

	// ветки AddFront: empty/non-empty
	l.AddFront(10)
	l.AddFront(5)
	l.AddBack(20) // 5,10,20

	assert.True(t, l.AddBefore(10, 7)) // 5,7,10,20
	assert.True(t, l.AddAfter(10, 15)) // 5,7,10,15,20
	assert.Equal(t, []int{5, 7, 10, 15, 20}, l.ToSlice())

	assert.True(t, l.DeleteValue(10)) // middle
	assert.True(t, l.DeleteValue(5))  // head
	assert.True(t, l.DeleteValue(20)) // tail
	assert.Equal(t, []int{7, 15}, l.ToSlice())

	assert.True(t, l.DeleteFront())
	assert.True(t, l.DeleteBack())
	assert.True(t, l.IsEmpty())

	l.FromSlice([]int{1, 2, 3})
	assert.Equal(t, []int{1, 2, 3}, l.ToSlice())
	l.Clear()
	assert.True(t, l.IsEmpty())
}
func TestList_Serialization(t *testing.T) {
	tmp := t.TempDir()
	l := NewList()
	l.FromSlice([]int{5, 10, 15})

	orig := l.ToSlice()

	binPath := filepath.Join(tmp, "list.gob")
	assert.NoError(t, SaveBinary(binPath, orig))
	var binVals []int
	assert.NoError(t, LoadBinary(binPath, &binVals))
	l2 := NewList()
	l2.FromSlice(binVals)
	assert.Equal(t, orig, l2.ToSlice())

	txtPath := filepath.Join(tmp, "list.json")
	assert.NoError(t, SaveText(txtPath, orig))
	var txtVals []int
	assert.NoError(t, LoadText(txtPath, &txtVals))
	l3 := NewList()
	l3.FromSlice(txtVals)
	assert.Equal(t, orig, l3.ToSlice())
}
