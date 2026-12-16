package cli

import (
	"encoding/json"
	"strings"
)

type cbmcSourceLoc struct {
	File     string `json:"file"`
	Line     string `json:"line"`
	Function string `json:"function"`
}

type cbmcTraceStep struct {
	StepType       string        `json:"stepType"`
	Property       string        `json:"property"`
	Reason         string        `json:"reason"`
	SourceLocation cbmcSourceLoc `json:"sourceLocation"`
}

type cbmcResultItem struct {
	Property       string          `json:"property"`
	Status         string          `json:"status"`
	Description    string          `json:"description"`
	SourceLocation cbmcSourceLoc   `json:"sourceLocation"`
	Trace          []cbmcTraceStep `json:"trace"`
}

type cbmcMessage struct {
	Result []cbmcResultItem `json:"result"`
}

type cbmcFailure struct {
	File    string
	Line    string
	Message string
}

func isUserSourceFile(file string) bool {
	return strings.HasSuffix(file, ".bt") || strings.HasSuffix(file, ".bh") || strings.HasSuffix(file, ".bp")
}

func hasLoc(loc cbmcSourceLoc) bool {
	return loc.File != "" && loc.Line != ""
}

func resolveFailureLocation(item cbmcResultItem) cbmcSourceLoc {
	if isUserSourceFile(item.SourceLocation.File) && item.SourceLocation.Line != "" {
		return item.SourceLocation
	}

	var callStack []cbmcSourceLoc
	var lastUserLoc cbmcSourceLoc

	pickFromStack := func() (cbmcSourceLoc, bool) {
		for i := len(callStack) - 1; i >= 0; i-- {
			if isUserSourceFile(callStack[i].File) && callStack[i].Line != "" {
				return callStack[i], true
			}
		}
		if hasLoc(lastUserLoc) {
			return lastUserLoc, true
		}
		return cbmcSourceLoc{}, false
	}

	for _, step := range item.Trace {
		if isUserSourceFile(step.SourceLocation.File) && step.SourceLocation.Line != "" {
			lastUserLoc = step.SourceLocation
		}
		switch step.StepType {
		case "function-call":
			callStack = append(callStack, step.SourceLocation)
		case "function-return":
			if len(callStack) > 0 {
				callStack = callStack[:len(callStack)-1]
			}
		case "failure":
			if item.Property == "" || step.Property == item.Property {
				if isUserSourceFile(step.SourceLocation.File) && step.SourceLocation.Line != "" {
					return step.SourceLocation
				}
				if loc, ok := pickFromStack(); ok {
					return loc
				}
				if hasLoc(step.SourceLocation) {
					return step.SourceLocation
				}
				return item.SourceLocation
			}
		}
	}

	if loc, ok := pickFromStack(); ok {
		return loc
	}
	return item.SourceLocation
}

func parseCBMCFailures(raw []byte) []cbmcFailure {
	var msgs []cbmcMessage
	if err := json.Unmarshal(raw, &msgs); err != nil {
		return nil
	}

	seen := map[string]bool{}
	var failures []cbmcFailure
	for _, msg := range msgs {
		for _, item := range msg.Result {
			if item.Status != "FAILURE" {
				continue
			}
			loc := resolveFailureLocation(item)
			file := loc.File
			line := loc.Line
			if file == "" {
				file = "<unknown>"
			}
			if line == "" {
				line = "0"
			}
			key := file + ":" + line
			if seen[key] {
				continue
			}
			seen[key] = true
			desc := strings.TrimSpace(item.Description)
			if desc == "" {
				desc = "verification failed"
			}
			failures = append(failures, cbmcFailure{
				File:    file,
				Line:    line,
				Message: desc,
			})
		}
	}
	return failures
}
