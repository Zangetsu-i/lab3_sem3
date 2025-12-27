package ds

type htEntry struct {
	key   int
	value int
	next  *htEntry
}

type HashTable struct {
	buckets []*htEntry
	count   int
}

func NewHashTable(size int) *HashTable {
	if size < 1 {
		size = 1
	}
	return &HashTable{buckets: make([]*htEntry, size)}
}

func (h *HashTable) Size() int { return h.count }
func (h *HashTable) IsEmpty() bool { return h.count == 0 }

func (h *HashTable) hash(key int) int {
	if key < 0 {
		key = -key
	}
	return key % len(h.buckets)
}

func (h *HashTable) Insert(key, value int) {
	i := h.hash(key)
	for e := h.buckets[i]; e != nil; e = e.next {
		if e.key == key {
			e.value = value
			return
		}
	}
	h.buckets[i] = &htEntry{key: key, value: value, next: h.buckets[i]}
	h.count++
}

func (h *HashTable) Get(key int) (int, bool) {
	i := h.hash(key)
	for e := h.buckets[i]; e != nil; e = e.next {
		if e.key == key {
			return e.value, true
		}
	}
	return 0, false
}

func (h *HashTable) Contains(key int) bool {
	_, ok := h.Get(key)
	return ok
}

func (h *HashTable) Remove(key int) bool {
	i := h.hash(key)
	var prev *htEntry
	cur := h.buckets[i]
	for cur != nil {
		if cur.key == key {
			if prev == nil {
				h.buckets[i] = cur.next
			} else {
				prev.next = cur.next
			}
			h.count--
			return true
		}
		prev = cur
		cur = cur.next
	}
	return false
}

func (h *HashTable) Clear() {
	for i := range h.buckets {
		h.buckets[i] = nil
	}
	h.count = 0
}

// Для сериализации удобно хранить как список пар
type KV struct {
	Key   int `json:"key"`
	Value int `json:"value"`
}

func (h *HashTable) ToSlice() []KV {
	out := make([]KV, 0, h.count)
	for _, b := range h.buckets {
		for e := b; e != nil; e = e.next {
			out = append(out, KV{Key: e.key, Value: e.value})
		}
	}
	return out
}

func (h *HashTable) FromSlice(kvs []KV) {
	h.Clear()
	for _, kv := range kvs {
		h.Insert(kv.Key, kv.Value)
	}
}