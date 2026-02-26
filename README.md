# Kern C Compiler 
The Kern C Compiler is custom C language frontend that uses a demand-driven incremental compiler design to avoid as many redundant operations as possible by using an internal query system. Kern C is supposed to be build system-agnostic.

Kern C is more of a proof of concept in which I want to explore demand-driven compilation. For simple projects, the traditional single-pass compilation pipeline (think of GCC) is way faster and less expensive.

## Immediate Goals
- Lexer
- Parser
- AST generation
- TAC->SSA
- Custom machine-independent IR
- Basic C99 compatibility
- Interaction with make

## Long-Term Compiler Goals
- Demand-driven compilation that avoids reruns of operations with the identical input
- Built-in macro checks _during_ compilation, effectively moving away from traditional pre-processing
- Breaking down individual source files into fragments
- Allowing syntactic shortcuts while ensuring the validity of original code
- Allowing additional Kern-C exclusive features
- Allowing multiple C standards

## Planned Standards
- [ ] C99 (High Priority)
- [ ] C11
- [ ] C17/18
- [ ] C23 (Difficult since the final reference is paywalled)

## Planned Targets
- [ ] x86_64 Linux
- [ ] x86_64 EFI
- [ ] x86_64 Windows
- [ ] RISC-V RV32I
- [ ] RISC-V RV64I
- [ ] RISC-V RV32GC
- [ ] RISC-V RV64GC
- [ ] RISC-V RV32IMC
- [ ] RISC-V RV64IMC
- [ ] RISC-V RV32IMAC
- [ ] RISC-V RV64IMAC

## Planned Kern Extensions
- Compressed switch-case arms: Allowing not only ranges but also comma-separated values in one case
- Additional keywords: `asm`
- Additional operators: `..` (range), `..=` (inclusive range)
