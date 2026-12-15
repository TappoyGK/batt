package platform

import (
	"os"
	"path/filepath"
	"testing"
)

func TestParseManifestSDL(t *testing.T) {
	toml := `
name = "sdl_app"
version = "0.1.0"
bp = "sdl_app.bp"
impl = ["impl/main.c"]
mock = ["mock/main.c"]

[build]
pkg_config = ["sdl3"]

[build.macos]
ldflags = ["-framework", "Cocoa"]

[verify]
unwind = 8

[verify.ci]
unwind = 16
`
	m, err := ParseManifest("platform.toml", toml)
	if err != nil {
		t.Fatalf("ParseManifest failed: %v", err)
	}
	if m.Name != "sdl_app" || m.Version != "0.1.0" || m.BP != "sdl_app.bp" {
		t.Fatalf("unexpected basic fields: %+v", m)
	}
	if len(m.Build.PkgConfig) != 1 || m.Build.PkgConfig[0] != "sdl3" {
		t.Fatalf("unexpected pkg_config: %+v", m.Build.PkgConfig)
	}
	if m.EffectiveVerify(false).Unwind != 8 || m.EffectiveVerify(true).Unwind != 16 {
		t.Fatalf("unexpected verify unwind: default=%d ci=%d", m.EffectiveVerify(false).Unwind, m.EffectiveVerify(true).Unwind)
	}
}

func TestResolveSearchPathOrder(t *testing.T) {
	tmp := t.TempDir()
	dir1 := filepath.Join(tmp, "p1", "demo")
	dir2 := filepath.Join(tmp, "p2", "demo")
	if err := os.MkdirAll(dir1, 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.MkdirAll(dir2, 0o755); err != nil {
		t.Fatal(err)
	}
	m1 := "name = \"demo\"\nversion = \"1.0.0\"\nbp = \"demo.bp\"\nimpl = [\"a.c\"]\n"
	m2 := "name = \"demo\"\nversion = \"2.0.0\"\nbp = \"demo.bp\"\nimpl = [\"b.c\"]\n"
	if err := os.WriteFile(filepath.Join(dir1, "platform.toml"), []byte(m1), 0o644); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(dir2, "platform.toml"), []byte(m2), 0o644); err != nil {
		t.Fatal(err)
	}

	got, err := Resolve("demo", []string{filepath.Join(tmp, "p1")}, filepath.Join(tmp, "p2"))
	if err != nil {
		t.Fatalf("Resolve failed: %v", err)
	}
	if got.Version != "1.0.0" {
		t.Fatalf("expected p1 to take precedence, got version %s", got.Version)
	}
}
