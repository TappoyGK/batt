package platform

import (
	"fmt"
	"os"
	"path/filepath"
	"runtime"
	"strconv"
	"strings"
)

type BuildConfig struct {
	PkgConfig []string
	CFlags    []string
	LDFlags   []string
}

type VerifyConfig struct {
	Unwind int
	MaxLen int
}

type Manifest struct {
	Dir      string
	Name     string
	Version  string
	BP       string
	Impl     []string
	Mock     []string
	Build    BuildConfig
	BuildOS  map[string]BuildConfig
	Verify   VerifyConfig
	VerifyCI VerifyConfig
}

func (m *Manifest) EffectiveVerify(ci bool) VerifyConfig {
	cfg := m.Verify
	if ci {
		if m.VerifyCI.Unwind > 0 {
			cfg.Unwind = m.VerifyCI.Unwind
		}
		if m.VerifyCI.MaxLen > 0 {
			cfg.MaxLen = m.VerifyCI.MaxLen
		}
	}
	if cfg.MaxLen == 0 {
		if ci {
			cfg.MaxLen = 4
		} else {
			cfg.MaxLen = 2
		}
	}
	return cfg
}

func (m *Manifest) EffectiveBuild() BuildConfig {
	cfg := BuildConfig{
		PkgConfig: append([]string(nil), m.Build.PkgConfig...),
		CFlags:    append([]string(nil), m.Build.CFlags...),
		LDFlags:   append([]string(nil), m.Build.LDFlags...),
	}
	osKey := runtime.GOOS
	if osKey == "darwin" {
		osKey = "macos"
	}
	if osCfg, ok := m.BuildOS[osKey]; ok {
		cfg.PkgConfig = append(cfg.PkgConfig, osCfg.PkgConfig...)
		cfg.CFlags = append(cfg.CFlags, osCfg.CFlags...)
		cfg.LDFlags = append(cfg.LDFlags, osCfg.LDFlags...)
	}
	return cfg
}

func (m *Manifest) BPPath() string {
	return filepath.Join(m.Dir, m.BP)
}

func (m *Manifest) ImplPaths() []string {
	res := make([]string, len(m.Impl))
	for i, p := range m.Impl {
		res[i] = filepath.Join(m.Dir, p)
	}
	return res
}

func (m *Manifest) MockPaths() []string {
	res := make([]string, len(m.Mock))
	for i, p := range m.Mock {
		res[i] = filepath.Join(m.Dir, p)
	}
	return res
}

func Resolve(platformName string, cliPaths []string, envPath string) (*Manifest, error) {
	var searchPaths []string
	searchPaths = append(searchPaths, cliPaths...)
	if envPath != "" {
		for _, p := range filepath.SplitList(envPath) {
			if p != "" {
				searchPaths = append(searchPaths, p)
			}
		}
	}
	if len(searchPaths) == 0 {
		searchPaths = []string{"."}
	}

	var tried []string
	for _, base := range searchPaths {
		dir := filepath.Join(base, platformName)
		manifestPath := filepath.Join(dir, "platform.toml")
		tried = append(tried, manifestPath)
		data, err := os.ReadFile(manifestPath)
		if err != nil {
			if os.IsNotExist(err) {
				continue
			}
			return nil, fmt.Errorf("failed to read %s: %w", manifestPath, err)
		}
		m, err := ParseManifest(manifestPath, string(data))
		if err != nil {
			return nil, err
		}
		m.Dir = dir
		if m.Name != platformName {
			return nil, fmt.Errorf("%s: manifest name %q does not match platform %q", manifestPath, m.Name, platformName)
		}
		return m, nil
	}
	return nil, fmt.Errorf("platform %q not found (searched: %s)", platformName, strings.Join(tried, ", "))
}

func ParseManifest(filename, content string) (*Manifest, error) {
	m := &Manifest{
		BuildOS: map[string]BuildConfig{},
	}
	section := ""
	lines := strings.Split(content, "\n")
	for idx, raw := range lines {
		lineNum := idx + 1
		line := strings.TrimSpace(stripComment(raw))
		if line == "" {
			continue
		}
		if strings.HasPrefix(line, "[") && strings.HasSuffix(line, "]") {
			section = strings.TrimSpace(line[1 : len(line)-1])
			continue
		}
		eq := strings.IndexByte(line, '=')
		if eq < 0 {
			return nil, fmt.Errorf("%s:%d: expected '='", filename, lineNum)
		}
		key := strings.TrimSpace(line[:eq])
		val := strings.TrimSpace(line[eq+1:])

		switch section {
		case "":
			switch key {
			case "name":
				s, err := parseTOMLString(val)
				if err != nil {
					return nil, fmt.Errorf("%s:%d: name: %w", filename, lineNum, err)
				}
				m.Name = s
			case "version":
				s, err := parseTOMLString(val)
				if err != nil {
					return nil, fmt.Errorf("%s:%d: version: %w", filename, lineNum, err)
				}
				m.Version = s
			case "bp":
				s, err := parseTOMLString(val)
				if err != nil {
					return nil, fmt.Errorf("%s:%d: bp: %w", filename, lineNum, err)
				}
				m.BP = s
			case "impl":
				arr, err := parseTOMLStringArray(val)
				if err != nil {
					return nil, fmt.Errorf("%s:%d: impl: %w", filename, lineNum, err)
				}
				m.Impl = arr
			case "mock":
				arr, err := parseTOMLStringArray(val)
				if err != nil {
					return nil, fmt.Errorf("%s:%d: mock: %w", filename, lineNum, err)
				}
				m.Mock = arr
			default:
				return nil, fmt.Errorf("%s:%d: unknown key %q", filename, lineNum, key)
			}
		case "build":
			if err := applyBuildKey(&m.Build, key, val); err != nil {
				return nil, fmt.Errorf("%s:%d: %w", filename, lineNum, err)
			}
		case "verify":
			switch key {
			case "unwind":
				n, err := strconv.Atoi(val)
				if err != nil || n <= 0 {
					return nil, fmt.Errorf("%s:%d: unwind must be a positive integer", filename, lineNum)
				}
				m.Verify.Unwind = n
			case "max_len":
				n, err := strconv.Atoi(val)
				if err != nil || n <= 0 {
					return nil, fmt.Errorf("%s:%d: max_len must be a positive integer", filename, lineNum)
				}
				m.Verify.MaxLen = n
			default:
				return nil, fmt.Errorf("%s:%d: unknown key %q in [verify]", filename, lineNum, key)
			}
		case "verify.ci":
			switch key {
			case "unwind":
				n, err := strconv.Atoi(val)
				if err != nil || n <= 0 {
					return nil, fmt.Errorf("%s:%d: unwind must be a positive integer", filename, lineNum)
				}
				m.VerifyCI.Unwind = n
			case "max_len":
				n, err := strconv.Atoi(val)
				if err != nil || n <= 0 {
					return nil, fmt.Errorf("%s:%d: max_len must be a positive integer", filename, lineNum)
				}
				m.VerifyCI.MaxLen = n
			default:
				return nil, fmt.Errorf("%s:%d: unknown key %q in [verify.ci]", filename, lineNum, key)
			}
		default:
			if strings.HasPrefix(section, "build.") {
				osName := strings.TrimPrefix(section, "build.")
				cfg := m.BuildOS[osName]
				if err := applyBuildKey(&cfg, key, val); err != nil {
					return nil, fmt.Errorf("%s:%d: %w", filename, lineNum, err)
				}
				m.BuildOS[osName] = cfg
			} else {
				return nil, fmt.Errorf("%s:%d: unknown section [%s]", filename, lineNum, section)
			}
		}
	}

	if m.Name == "" {
		return nil, fmt.Errorf("%s: missing required field 'name'", filename)
	}
	if m.Version == "" {
		return nil, fmt.Errorf("%s: missing required field 'version'", filename)
	}
	if m.BP == "" {
		return nil, fmt.Errorf("%s: missing required field 'bp'", filename)
	}
	if len(m.Impl) == 0 {
		return nil, fmt.Errorf("%s: 'impl' must contain at least one file", filename)
	}
	return m, nil
}

func applyBuildKey(cfg *BuildConfig, key, val string) error {
	arr, err := parseTOMLStringArray(val)
	if err != nil {
		return fmt.Errorf("%s: %w", key, err)
	}
	switch key {
	case "pkg_config":
		cfg.PkgConfig = arr
	case "cflags":
		cfg.CFlags = arr
	case "ldflags":
		cfg.LDFlags = arr
	default:
		return fmt.Errorf("unknown key %q", key)
	}
	return nil
}

func stripComment(line string) string {
	inStr := false
	escaped := false
	for i := 0; i < len(line); i++ {
		c := line[i]
		if inStr {
			if escaped {
				escaped = false
			} else if c == '\\' {
				escaped = true
			} else if c == '"' {
				inStr = false
			}
			continue
		}
		if c == '"' {
			inStr = true
		} else if c == '#' {
			return line[:i]
		}
	}
	return line
}

func parseTOMLString(val string) (string, error) {
	if len(val) < 2 || val[0] != '"' || val[len(val)-1] != '"' {
		return "", fmt.Errorf("expected double-quoted string: %s", val)
	}
	s, err := strconv.Unquote(val)
	if err != nil {
		return "", err
	}
	return s, nil
}

func parseTOMLStringArray(val string) ([]string, error) {
	if len(val) < 2 || val[0] != '[' || val[len(val)-1] != ']' {
		return nil, fmt.Errorf("expected array [...]: %s", val)
	}
	inner := strings.TrimSpace(val[1 : len(val)-1])
	if inner == "" {
		return nil, nil
	}
	var res []string
	i := 0
	for i < len(inner) {
		for i < len(inner) && (inner[i] == ' ' || inner[i] == '\t') {
			i++
		}
		if i >= len(inner) {
			break
		}
		if inner[i] != '"' {
			return nil, fmt.Errorf("array elements must be strings")
		}
		start := i
		i++
		escaped := false
		for i < len(inner) {
			if escaped {
				escaped = false
			} else if inner[i] == '\\' {
				escaped = true
			} else if inner[i] == '"' {
				i++
				break
			}
			i++
		}
		s, err := strconv.Unquote(inner[start:i])
		if err != nil {
			return nil, err
		}
		res = append(res, s)
		for i < len(inner) && (inner[i] == ' ' || inner[i] == '\t') {
			i++
		}
		if i < len(inner) {
			if inner[i] != ',' {
				return nil, fmt.Errorf("expected ',' between array elements")
			}
			i++
		}
	}
	return res, nil
}
