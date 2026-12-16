package module

import (
	"fmt"
	"os"
	"path/filepath"
	"sort"
	"strings"

	"batt0/internal/ast"
	"batt0/internal/parser"
)

type loader struct {
	platformName       string
	platformModulesDir string
	visiting           map[string]bool
	visited            map[string]bool
	loaded             map[string]*ast.Module
	order              []*ast.Module
}

// Load resolves and parses all transitively used modules in topological order (dependencies first).
func Load(mainSF *ast.SourceFile, mainDir string, platformModulesDir string) ([]*ast.Module, error) {
	l := &loader{
		platformName:       mainSF.PlatformName,
		platformModulesDir: platformModulesDir,
		visiting:           map[string]bool{},
		visited:            map[string]bool{},
		loaded:             map[string]*ast.Module{},
	}
	for _, u := range mainSF.Uses {
		if err := l.loadOne(u.Name, mainDir, u.Pos.String()); err != nil {
			return nil, err
		}
	}
	return l.order, nil
}

func (l *loader) findHeader(name, fromDir string) (string, error) {
	localPath := filepath.Join(fromDir, name+".bh")
	if info, err := os.Stat(localPath); err == nil && !info.IsDir() {
		return localPath, nil
	}
	if l.platformModulesDir != "" {
		platPath := filepath.Join(l.platformModulesDir, name+".bh")
		if info, err := os.Stat(platPath); err == nil && !info.IsDir() {
			return platPath, nil
		}
	}
	return "", fmt.Errorf("module %q not found (expected %s.bh)", name, name)
}

func (l *loader) loadOne(name, fromDir, refPos string) error {
	if l.visiting[name] {
		return fmt.Errorf("%s: cyclic module dependency involving %q", refPos, name)
	}
	if l.visited[name] {
		return nil
	}
	bhPath, err := l.findHeader(name, fromDir)
	if err != nil {
		return fmt.Errorf("%s: %w", refPos, err)
	}
	bhData, err := os.ReadFile(bhPath)
	if err != nil {
		return fmt.Errorf("%s: failed to read %s: %w", refPos, bhPath, err)
	}
	hf, err := parser.ParseHeader(bhPath, string(bhData))
	if err != nil {
		return err
	}
	if hf.PlatformName != "" && hf.PlatformName != l.platformName {
		return fmt.Errorf("%s: module %q declares platform %q, expected %q", hf.PlatformPos, name, hf.PlatformName, l.platformName)
	}

	bhDir := filepath.Dir(bhPath)
	implPath := filepath.Join(bhDir, name+".bt")
	var files []*ast.SourceFile
	if info, err := os.Stat(implPath); err == nil {
		if info.IsDir() {
			entries, err := os.ReadDir(implPath)
			if err != nil {
				return fmt.Errorf("failed to read module directory %s: %w", implPath, err)
			}
			var btNames []string
			for _, ent := range entries {
				if !ent.IsDir() && strings.HasSuffix(ent.Name(), ".bt") {
					btNames = append(btNames, ent.Name())
				}
			}
			sort.Strings(btNames)
			if len(btNames) == 0 && len(hf.FuncSigs) > 0 {
				return fmt.Errorf("module directory %s contains no .bt files", implPath)
			}
			for _, fn := range btNames {
				p := filepath.Join(implPath, fn)
				data, err := os.ReadFile(p)
				if err != nil {
					return fmt.Errorf("failed to read %s: %w", p, err)
				}
				sf, err := parser.ParseSource(p, string(data))
				if err != nil {
					return err
				}
				if sf.PlatformName != "" && sf.PlatformName != l.platformName {
					return fmt.Errorf("%s: module %q file declares platform %q, expected %q", sf.PlatformPos, name, sf.PlatformName, l.platformName)
				}
				files = append(files, sf)
			}
		} else {
			data, err := os.ReadFile(implPath)
			if err != nil {
				return fmt.Errorf("failed to read %s: %w", implPath, err)
			}
			sf, err := parser.ParseSource(implPath, string(data))
			if err != nil {
				return err
			}
			if sf.PlatformName != "" && sf.PlatformName != l.platformName {
				return fmt.Errorf("%s: module %q file declares platform %q, expected %q", sf.PlatformPos, name, sf.PlatformName, l.platformName)
			}
			files = append(files, sf)
		}
	} else if len(hf.FuncSigs) > 0 {
		return fmt.Errorf("missing implementation for module %q (expected %s)", name, implPath)
	}

	l.visiting[name] = true
	for _, u := range hf.Uses {
		if err := l.loadOne(u.Name, bhDir, u.Pos.String()); err != nil {
			return err
		}
	}
	for _, sf := range files {
		for _, u := range sf.Uses {
			if err := l.loadOne(u.Name, bhDir, u.Pos.String()); err != nil {
				return err
			}
		}
	}
	delete(l.visiting, name)
	l.visited[name] = true

	mod := &ast.Module{
		Name:   name,
		Header: hf,
		Files:  files,
	}
	l.loaded[name] = mod
	l.order = append(l.order, mod)
	return nil
}
