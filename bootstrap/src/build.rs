#[cfg(unix)]
use std::env;
use std::ffi::OsStr;
use std::fs;
use std::io;
use std::path::{Path, PathBuf};
use std::process::{self, Command, ExitStatus};

const CC_ARGS: &[&str] = &[
    "-I.",
    "-std=c17",
    "main.c",
    "runtime.c",
    "cli.c",
    "-o",
    "program",
];

fn write_bundle(dir: &Path, value: u8) -> io::Result<()> {
    let generated = format!(
        "#include <batt_cli.h>

uint8_t batt_main(BattCtx *ctx, BattCli *io, BattArgs args) {{
    (void)ctx;
    (void)io;
    (void)args;
    return {value};
}}
"
    );
    fs::write(dir.join("main.c"), generated)?;
    fs::write(
        dir.join("batt_cli.h"),
        include_bytes!("../../runtime/batt_cli.h"),
    )?;
    fs::write(
        dir.join("runtime.c"),
        include_bytes!("../../runtime/runtime.c"),
    )?;
    fs::write(dir.join("cli.c"), include_bytes!("../../runtime/cli.c"))?;
    fs::write(dir.join("cc-args.txt"), CC_ARGS.join("\n") + "\n")
}

// Stage beside the destination so the final rename stays on the same filesystem.
struct StagingDir(PathBuf);

impl StagingDir {
    fn new(parent: &Path) -> io::Result<Self> {
        let mut builder = fs::DirBuilder::new();
        #[cfg(unix)]
        {
            use std::os::unix::fs::DirBuilderExt;
            builder.mode(0o700);
        }
        for n in 0..100 {
            let path = parent.join(format!(".batt-{}-{n}", process::id()));
            match builder.create(&path) {
                Ok(()) => return Ok(Self(path)),
                Err(e) if e.kind() == io::ErrorKind::AlreadyExists => continue,
                Err(e) => return Err(e),
            }
        }
        Err(io::Error::new(
            io::ErrorKind::AlreadyExists,
            "一時ディレクトリを作成できません",
        ))
    }
}

impl Drop for StagingDir {
    fn drop(&mut self) {
        let _ = fs::remove_dir_all(&self.0);
    }
}

pub enum Output<'a> {
    Executable(&'a OsStr),
    Sources,
}

#[cfg(unix)]
fn run_exact(program: &Path, dir: &Path) -> io::Result<ExitStatus> {
    use std::ffi::{CString, c_char, c_int};
    use std::os::unix::{ffi::OsStrExt, process::CommandExt};

    unsafe extern "C" {
        fn execv(path: *const c_char, argv: *const *const c_char) -> c_int;
    }

    // The default execvp may retry ENOEXEC with /bin/sh. Use execv with the
    // resolved path, keeping Command's working directory and child reaping.
    let executable = CString::new(program.as_os_str().as_bytes())?;
    let args: Vec<_> = CC_ARGS.iter().map(|s| CString::new(*s).unwrap()).collect();
    let mut child = Command::new(program);
    child.current_dir(dir);
    // SAFETY: after fork we only populate a fixed-size stack array and call
    // execv. All C strings live through that call. On failure, return errno
    // directly so Command never attempts a second exec.
    unsafe {
        child.pre_exec(move || {
            let mut argv = [std::ptr::null(); CC_ARGS.len() + 2];
            argv[0] = executable.as_ptr();
            for (slot, arg) in argv[1..].iter_mut().zip(&args) {
                *slot = arg.as_ptr();
            }
            execv(executable.as_ptr(), argv.as_ptr());
            Err(io::Error::last_os_error())
        });
    }
    child.status()
}

#[cfg(unix)]
fn run_cc(cc: &OsStr, dir: &Path) -> io::Result<ExitStatus> {
    if cc.as_encoded_bytes().contains(&b'/') {
        return run_exact(&std::path::absolute(cc)?, dir);
    }
    let mut error = io::Error::from(io::ErrorKind::NotFound);
    let path = env::var_os("PATH").ok_or_else(|| io::Error::from(io::ErrorKind::NotFound))?;
    for base in env::split_paths(&path) {
        let candidate = std::path::absolute(base.join(cc))?;
        if !candidate.is_file() {
            continue;
        }
        match run_exact(&candidate, dir) {
            Err(e) if e.kind() == io::ErrorKind::PermissionDenied => error = e,
            result => return result,
        }
    }
    Err(error)
}

#[cfg(not(unix))]
fn run_cc(cc: &OsStr, dir: &Path) -> io::Result<ExitStatus> {
    Command::new(cc).current_dir(dir).args(CC_ARGS).status()
}

pub fn produce(source: &Path, dest: &Path, value: u8, mode: Output<'_>) -> io::Result<()> {
    let dest = std::path::absolute(dest)?;
    let parent = dest
        .parent()
        .ok_or_else(|| io::Error::other("出力先が不正です"))?;
    if dest.try_exists()? {
        if matches!(mode, Output::Sources) {
            return Err(io::Error::other(
                "出力先には新しいディレクトリを指定してください",
            ));
        }
        if dest.canonicalize()? == source.canonicalize()? {
            return Err(io::Error::other("入力ファイルは上書きできません"));
        }
    }

    let staging = StagingDir::new(parent)?;
    let dir = staging.0.join("bundle");
    fs::create_dir(&dir)?;
    write_bundle(&dir, value)?;
    match mode {
        Output::Sources => fs::rename(dir, dest),
        Output::Executable(cc) => {
            let command = cc.to_string_lossy();
            let status = run_cc(cc, &dir)
                .map_err(|e| io::Error::new(e.kind(), format!("{command}: {e}")))?;
            if !status.success() {
                return Err(io::Error::other(format!("{command}: {status}")));
            }
            let program = dir.join("program");
            let metadata = fs::symlink_metadata(&program)?;
            if !metadata.is_file() {
                return Err(io::Error::other(
                    "C コンパイラの出力が通常ファイルではありません",
                ));
            }
            #[cfg(unix)]
            {
                use std::os::unix::fs::PermissionsExt;
                if metadata.permissions().mode() & 0o111 == 0 {
                    return Err(io::Error::other("C コンパイラの出力に実行権限がありません"));
                }
            }
            fs::rename(program, dest)
        }
    }
}
