package ds

import (
    "path/filepath"
    "testing"
    "github.com/stretchr/testify/assert"
)

func TestSList_Branches(t *testing.T) {
	l := NewSList()

	assert.True(t, l.IsEmpty())
	assert.Equal(t, 0, l.Size())
	assert.False(t, l.DeleteFront())
	assert.False(t, l.DeleteValue(10))
	assert.False(t, l.AddAfter(1, 2))
	assert.False(t, l.Search(123))

	l.AddFront(2)     // list: 2
	l.AddBack(3)      // list: 2,3
	l.AddFront(1)     // list: 1,2,3
	assert.Equal(t, []int{1, 2, 3}, l.ToSlice())
	assert.False(t, l.IsEmpty())
	assert.Equal(t, 3, l.Size())

	assert.True(t, l.AddAfter(2, 99))   // 1,2,99,3
	assert.False(t, l.AddAfter(777, 5)) // not found
	assert.Equal(t, []int{1, 2, 99, 3}, l.ToSlice())

	assert.True(t, l.Search(99))
	assert.False(t, l.Search(-1))

	assert.True(t, l.DeleteFront()) // 2,99,3
	assert.Equal(t, []int{2, 99, 3}, l.ToSlice())

	assert.True(t, l.DeleteValue(2)) // 99,3
	assert.Equal(t, []int{99, 3}, l.ToSlice())

	assert.True(t, l.DeleteValue(99)) // 3
	assert.Equal(t, []int{3}, l.ToSlice())

	assert.False(t, l.DeleteValue(999))

	l.FromSlice([]int{10, 20, 30})
	assert.Equal(t, []int{10, 20, 30}, l.ToSlice())
	l.Clear()
	assert.True(t, l.IsEmpty())
	assert.Equal(t, 0, l.Size())
	assert.Equal(t, []int{}, l.ToSlice())
}
func TestSList_Serialization(t *testing.T) {
	tmp := t.TempDir()
	l := NewSList()
	l.FromSlice([]int{1, 2, 3, 4})

	orig := l.ToSlice()

	binPath := filepath.Join(tmp, "slist.gob")
	assert.NoError(t, SaveBinary(binPath, orig))
	var binVals []int
	assert.NoError(t, LoadBinary(binPath, &binVals))
	l2 := NewSList()
	l2.FromSlice(binVals)
	assert.Equal(t, orig, l2.ToSlice())

	txtPath := filepath.Join(tmp, "slist.json")
	assert.NoError(t, SaveText(txtPath, orig))
	var txtVals []int
	assert.NoError(t, LoadText(txtPath, &txtVals))
	l3 := NewSList()
	l3.FromSlice(txtVals)
	assert.Equal(t, orig, l3.ToSlice())
}

