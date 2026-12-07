<!-- This template is for PRs that change a unit (decomp work). For any other PR (tools, docs, CI, ...), delete all of it and describe the change in whatever way fits. -->

## Unit
`<unit path>`: <before>% -> <after>%  (`Matching`: yes/no)

<!-- For an imported library, use this form instead: -->
<!-- `<library>` from <source>: -->
<!-- - `<unit path>`: <before>% -> <after>%  (`Matching`: yes/no) -->

## Non-matching functions
| Function | Fuzzy % | What's left |
|---|---|---|

## Fakematches (docs/fakematches.md)
- <construct> at <file:line>: <why the original code plausibly looked like this>
- or: none

## Header changes
- <header outside the TU>: <what changed and why>
- or: none

## Name changes
<!-- List every symbol renamed in symbols.txt -->
- <old name> -> <new name>: <justification for new name>
- or: none

## Notes
What's left, lessons learned, uncertainties, etc.
