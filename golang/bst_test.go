package ds

import (
    "path/filepath"
    "testing"
    "github.com/stretchr/testify/assert"
)

func TestBST_All(t *testing.T) {
	t1 := NewBST()
	assert.True(t, t1.IsEmpty())
	assert.False(t, t1.Search(10))
	assert.False(t, t1.Remove(10))

	// insert
	assert.True(t, t1.Insert(50))
	assert.True(t, t1.Insert(30))
	assert.True(t, t1.Insert(70))
	assert.True(t, t1.Insert(20))
	assert.True(t, t1.Insert(40))
	assert.True(t, t1.Insert(60))
	assert.True(t, t1.Insert(80))
	assert.False(t, t1.Insert(70)) // duplicate
	assert.Equal(t, 7, t1.Size())

	assert.True(t, t1.Search(40))
	assert.False(t, t1.Search(999))

	// remove leaf
	assert.True(t, t1.Remove(20))
	// remove node with one child (после удаления 20 узел 30 имеет правого 40)
	assert.True(t, t1.Remove(30))
	// remove node with two children (50)
	assert.True(t, t1.Remove(50))

	in := t1.InOrder()
	// должно быть отсортировано и содержать оставшиеся элементы
	assert.True(t, len(in) > 0)
	for i := 1; i < len(in); i++ {
		assert.LessOrEqual(t, in[i-1], in[i])
	}

	t1.FromSlice([]int{5, 3, 7})
	assert.Equal(t, []int{3, 5, 7}, t1.InOrder())

	t1.Clear()
	assert.True(t, t1.IsEmpty())
}
func TestBST_Serialization(t *testing.T) {
	tmp := t.TempDir()
	b := NewBST()
	b.FromSlice([]int{50, 30, 70, 20, 40})

	orig := b.InOrder()

	binPath := filepath.Join(tmp, "bst.gob")
	assert.NoError(t, SaveBinary(binPath, orig))
	var binVals []int
	assert.NoError(t, LoadBinary(binPath, &binVals))
	b2 := NewBST()
	b2.FromSlice(binVals)
	assert.Equal(t, orig, b2.InOrder())

	txtPath := filepath.Join(tmp, "bst.json")
	assert.NoError(t, SaveText(txtPath, orig))
	var txtVals []int
	assert.NoError(t, LoadText(txtPath, &txtVals))
	b3 := NewBST()
	b3.FromSlice(txtVals)
	assert.Equal(t, orig, b3.InOrder())
}
