package ds

import (
    "path/filepath"
    "testing"
    "github.com/stretchr/testify/assert"
)


func TestArray_All(t *testing.T) {
	a := NewArray()

	assert.True(t, a.IsEmpty())
	assert.Equal(t, 0, a.Size())

	a.AddToEnd(10)
	a.AddToEnd(20)
	assert.False(t, a.IsEmpty())
	assert.Equal(t, 2, a.Size())
	assert.Equal(t, []int{10, 20}, a.ToSlice())

	assert.NoError(t, a.AddToIndex(1, 15))
	assert.Equal(t, []int{10, 15, 20}, a.ToSlice())

	v, err := a.Get(1)
	assert.NoError(t, err)
	assert.Equal(t, 15, v)

	assert.NoError(t, a.Replace(1, 99))
	assert.Equal(t, []int{10, 99, 20}, a.ToSlice())

	assert.NoError(t, a.DeleteAtIndex(1))
	assert.Equal(t, []int{10, 20}, a.ToSlice())


	_, err = a.Get(-1)
	assert.Error(t, err)
	_, err = a.Get(999)
	assert.Error(t, err)

	assert.Error(t, a.AddToIndex(-1, 1))
	assert.Error(t, a.AddToIndex(999, 1))

	assert.Error(t, a.DeleteAtIndex(-1))
	assert.Error(t, a.DeleteAtIndex(999))

	assert.Error(t, a.Replace(-1, 1))
	assert.Error(t, a.Replace(999, 1))

	a.FromSlice([]int{1, 2, 3})
	assert.Equal(t, []int{1, 2, 3}, a.ToSlice())
	assert.Equal(t, 3, a.Size())

	a.Clear()
	assert.True(t, a.IsEmpty())
	assert.Equal(t, 0, a.Size())
}

func TestArray_Serialization(t *testing.T) {
	tmp := t.TempDir()
	a := NewArray()
	a.FromSlice([]int{10, 20, 30})

	orig := a.ToSlice()

	// binary
	binPath := filepath.Join(tmp, "array.gob")
	assert.NoError(t, SaveBinary(binPath, orig))

	var binVals []int
	assert.NoError(t, LoadBinary(binPath, &binVals))

	a2 := NewArray()
	a2.FromSlice(binVals)
	assert.Equal(t, orig, a2.ToSlice())

	// text
	txtPath := filepath.Join(tmp, "array.json")
	assert.NoError(t, SaveText(txtPath, orig))

	var txtVals []int
	assert.NoError(t, LoadText(txtPath, &txtVals))

	a3 := NewArray()
	a3.FromSlice(txtVals)
	assert.Equal(t, orig, a3.ToSlice())
}

