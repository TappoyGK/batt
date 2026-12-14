//! CLI から受け取った検査済み C と共通ランタイムをステージングし、成果物を公開する。
#[cfg(unix)]
use std::env;
use std::ffi::OsStr;
use std::fs;
use std::io;
use std::path::{Path, PathBuf};
use std::process::{self, Command, ExitStatus};

const CC_ARGS: &[&str] = &[
    "-I.",
    "-std=c23",
    "-O0",
    "main.c",
    "runtime.c",
    "cli.c",
    "-o",
    "program",
];

fn write_bundle(dir: &Path, generated: &str, flags: &[&str]) -> io::Result<()> {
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
    fs::write(dir.join("cc-args.txt"), flags.join("\n") + "\n")
}

// 同一ファイルシステム上で確定できるよう、出力先の親に作る。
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
            "cannot create staging directory",
        ))
    }
}

impl Drop for StagingDir {
    fn drop(&mut self) {
        let _ = fs::remove_dir_all(&self.0);
    }
}

pub enum Output<'a> {
    Executable {
        cc: &'a OsStr,
        force: bool,
        opt: bool,
    },
    Sources,
}

#[cfg(unix)]
fn run_exact(program: &Path, dir: &Path, flags: &[&str; CC_ARGS.len()]) -> io::Result<ExitStatus> {
    use std::ffi::{CString, c_char, c_int};
    use std::os::unix::{ffi::OsStrExt, process::CommandExt};

    unsafe extern "C" {
        fn execv(path: *const c_char, argv: *const *const c_char) -> c_int;
    }

    // ENOEXEC 時のシェルへの再試行を避けるため execv を直接使う。
    let executable = CString::new(program.as_os_str().as_bytes())?;
    let args: Vec<_> = flags
        .iter()
        .map(|s| CString::new(*s))
        .collect::<Result<_, _>>()?;
    let mut child = Command::new(program);
    child.current_dir(dir);
    // SAFETY: 文字列を所有したまま、fork 後は固定長の引数列を作り execv を呼ぶ。
    // 失敗時は errno をそのまま返し、二度目の exec は行わない。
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
fn run_cc(cc: &OsStr, dir: &Path, flags: &[&str; CC_ARGS.len()]) -> io::Result<ExitStatus> {
    if cc.as_encoded_bytes().contains(&b'/') {
        return run_exact(&std::path::absolute(cc)?, dir, flags);
    }
    let mut error = io::Error::from(io::ErrorKind::NotFound);
    let path = env::var_os("PATH").ok_or_else(|| io::Error::from(io::ErrorKind::NotFound))?;
    for base in env::split_paths(&path) {
        let candidate = std::path::absolute(base.join(cc))?;
        if !candidate.is_file() {
            continue;
        }
        match run_exact(&candidate, dir, flags) {
            Err(e) if e.kind() == io::ErrorKind::PermissionDenied => error = e,
            result => return result,
        }
    }
    Err(error)
}

#[cfg(not(unix))]
fn run_cc(cc: &OsStr, dir: &Path, flags: &[&str; CC_ARGS.len()]) -> io::Result<ExitStatus> {
    Command::new(cc).current_dir(dir).args(flags).status()
}

pub fn produce(
    inputs: &[PathBuf],
    dest: &Path,
    generated: &str,
    mode: Output<'_>,
) -> io::Result<()> {
    let dest = std::path::absolute(dest)?;
    let parent = dest
        .parent()
        .ok_or_else(|| io::Error::other("invalid output path"))?;
    let mut flags = [""; CC_ARGS.len()];
    flags.copy_from_slice(CC_ARGS);
    if matches!(mode, Output::Executable { opt: true, .. }) {
        flags[2] = "-O2";
    }
    if let Ok(meta) = fs::symlink_metadata(&dest) {
        if !meta.is_file() || !matches!(mode, Output::Executable { force: true, .. }) {
            return Err(io::Error::other(
                "output exists (only --force can replace a regular executable)",
            ));
        }
        for input in inputs {
            #[cfg(unix)]
            let same = {
                use std::os::unix::fs::MetadataExt;
                let src = input.metadata()?;
                (src.dev(), src.ino()) == (meta.dev(), meta.ino())
            };
            #[cfg(not(unix))]
            let same = dest.canonicalize()? == input.canonicalize()?;
            if same {
                return Err(io::Error::other("refusing to replace an input file"));
            }
        }
    }
    let staging = StagingDir::new(parent)?;
    let dir = staging.0.join("bundle");
    fs::create_dir(&dir)?;
    write_bundle(&dir, generated, &flags)?;
    match mode {
        Output::Sources => fs::rename(dir, dest),
        Output::Executable { cc, force, .. } => {
            let command = cc.to_string_lossy();
            let status = run_cc(cc, &dir, &flags)
                .map_err(|e| io::Error::new(e.kind(), format!("{command}: {e}")))?;
            if !status.success() {
                return Err(io::Error::new(
                    io::ErrorKind::InvalidData,
                    format!("{command}: {status}"),
                ));
            }
            let program = dir.join("program");
            let metadata = fs::symlink_metadata(&program)?;
            if !metadata.is_file() {
                return Err(io::Error::other("compiler did not produce a regular file"));
            }
            #[cfg(unix)]
            {
                use std::os::unix::fs::PermissionsExt;
                if metadata.permissions().mode() & 0o111 == 0 {
                    return Err(io::Error::other("compiler output is not executable"));
                }
            }
            if force {
                fs::rename(program, dest)
            } else {
                fs::hard_link(program, dest)
            }
        }
    }
}
