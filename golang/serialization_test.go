package ds 

import (
	"os"
	"path/filepath"
	"testing"

	"github.com/stretchr/testify/assert"
)

type badJSON struct {
	F func()
}

func TestSerialize_ErrorBranches(t *testing.T) {
	tmp := t.TempDir()

	// 1) SaveBinary: ошибка создания файла (папка не существует)
	badDir := filepath.Join(tmp, "no_such_dir")
	err := SaveBinary(filepath.Join(badDir, "x.gob"), []int{1, 2, 3})
	assert.Error(t, err)

	// 2) LoadBinary: ошибка открытия файла (нет файла)
	err = LoadBinary(filepath.Join(tmp, "missing.gob"), &[]int{})
	assert.Error(t, err)

	// 3) LoadBinary: ошибка decode (файл есть, но не gob)
	notGob := filepath.Join(tmp, "not_gob.bin")
	assert.NoError(t, os.WriteFile(notGob, []byte("hello"), 0644))
	err = LoadBinary(notGob, &[]int{})
	assert.Error(t, err)

	// 4) SaveText: ошибка MarshalIndent (невалидный тип)
	err = SaveText(filepath.Join(tmp, "bad.json"), badJSON{})
	assert.Error(t, err)

	// 5) LoadText: ошибка чтения (нет файла)
	err = LoadText(filepath.Join(tmp, "missing.json"), &[]int{})
	assert.Error(t, err)

	// 6) LoadText: ошибка Unmarshal (файл есть, но не JSON)
	notJSON := filepath.Join(tmp, "not_json.json")
	assert.NoError(t, os.WriteFile(notJSON, []byte("{not json"), 0644))
	err = LoadText(notJSON, &[]int{})
	assert.Error(t, err)
}

func TestSerialize_MoreErrorBranches(t *testing.T) {
	tmp := t.TempDir()

	// 1) SaveText: ошибка os.WriteFile (пишем "в директорию", а не в файл)
	dirPath := filepath.Join(tmp, "as_dir")
	assert.NoError(t, os.Mkdir(dirPath, 0755))
	err := SaveText(dirPath, []int{1, 2, 3})
	assert.Error(t, err)

	// 2) LoadText: ошибка json.Unmarshal из-за неправильного out (nil / не pointer)
	jsonPath := filepath.Join(tmp, "ok.json")
	assert.NoError(t, os.WriteFile(jsonPath, []byte(`[1,2,3]`), 0644))

	// nil
	err = LoadText(jsonPath, nil)
	assert.Error(t, err)

	// не-указатель
	var notPtr []int
	err = LoadText(jsonPath, notPtr)
	assert.Error(t, err)
}

