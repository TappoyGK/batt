package main

import (
	"os"

	"batt0/internal/cli"
)

func main() {
	os.Exit(cli.Run(os.Args[1:], cli.IO{
		Stdout: os.Stdout,
		Stderr: os.Stderr,
	}))
}
