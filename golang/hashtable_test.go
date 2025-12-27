package ds

import (
    "path/filepath"
    "testing"
    "github.com/stretchr/testify/assert"
)

func TestHashTable_All(t *testing.T) {
	h := NewHashTable(2) // маленький размер, чтобы были коллизии
	assert.True(t, h.IsEmpty())
	_, ok := h.Get(1)
	assert.False(t, ok)
	assert.False(t, h.Remove(1))
	assert.False(t, h.Contains(1))

	h.Insert(1, 100)
	h.Insert(3, 300) // 1%2==1, 3%2==1 => коллизия/цепочка
	assert.Equal(t, 2, h.Size())
	assert.True(t, h.Contains(1))
	assert.True(t, h.Contains(3))

	v, ok := h.Get(3)
	assert.True(t, ok)
	assert.Equal(t, 300, v)

	// update existing key
	h.Insert(3, 333)
	v, ok = h.Get(3)
	assert.True(t, ok)
	assert.Equal(t, 333, v)

	assert.True(t, h.Remove(1))
	assert.False(t, h.Contains(1))
	assert.Equal(t, 1, h.Size())

	// serialization-friendly view
	kvs := h.ToSlice()
	h2 := NewHashTable(4)
	h2.FromSlice(kvs)
	assert.Equal(t, h.Size(), h2.Size())
	assert.True(t, h2.Contains(3))

	h.Clear()
	assert.True(t, h.IsEmpty())
}
func TestHashTable_Serialization(t *testing.T) {
	tmp := t.TempDir()
	h := NewHashTable(2)
	h.Insert(1, 100)
	h.Insert(3, 300)

	orig := h.ToSlice()

	binPath := filepath.Join(tmp, "ht.gob")
	assert.NoError(t, SaveBinary(binPath, orig))
	var binVals []KV
	assert.NoError(t, LoadBinary(binPath, &binVals))
	h2 := NewHashTable(2)
	h2.FromSlice(binVals)
	assert.Equal(t, h.Size(), h2.Size())

	txtPath := filepath.Join(tmp, "ht.json")
	assert.NoError(t, SaveText(txtPath, orig))
	var txtVals []KV
	assert.NoError(t, LoadText(txtPath, &txtVals))
	h3 := NewHashTable(2)
	h3.FromSlice(txtVals)
	assert.Equal(t, h.Size(), h3.Size())
}
