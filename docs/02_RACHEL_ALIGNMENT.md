# Alignment With MA283 Assessment

This file keeps the project aligned with the bonus project marking style.

## What To Show

High marks usually come from four things:

1. clear math beyond baseline lecture repetition
2. clear explanation of methods and choices
3. original use case and interpretation
4. visible independent work

## How This Project Matches

- Uses core MA283 material: matrices, rank, eigenvalues, eigenvectors
- Extends into graph Laplacian and algebraic connectivity
- Applies methods to a real rail network graph
- Interprets results in plain language, not only formulas

## Report Checklist

Keep the note direct and technical.

- define `A`, `D`, and `L = D - A`
- explain what `lambda_2` means for connectivity
- explain Fiedler vector clustering rule
- include one small worked example matrix
- show one real network result and explain it
- state limitations and next steps

## Implementation Evidence Checklist

- code compiles and runs
- tests exist for core matrix operations
- outputs are reproducible from input files
- commit history shows incremental progress

## Writing Style Rules

Use this style in the report and docs:

- short paragraphs
- concrete claims tied to outputs
- avoid vague hype language
- avoid generic filler
- cite data sources and references directly

## Minimal Submission Pack

- runnable C++ source
- one output table for clustering/metrics
- short note (`note.pdf`) with math and interpretation

## Common Mistakes To Avoid

- dumping results without interpretation
- using advanced terms without definitions
- claiming robustness without showing `lambda_2` or related evidence
- adding large side topics that are not implemented

Keep scope tight, explain decisions, and verify every claim with output.
