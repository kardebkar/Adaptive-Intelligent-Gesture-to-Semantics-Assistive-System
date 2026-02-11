# Contributing

## What to contribute
- Bug fixes in firmware (compile warnings, hardware compatibility)
- New gesture sets and datasets (anonymized)
- IMU fusion implementation
- TinyML inference on MCU
- Evaluation scripts and plotting

## Development conventions
- Keep firmware deterministic and fail-safe by default.
- Do not change default pins silently; update `config.h` and docs.
- Any new feature should include:
  - A short doc in `docs/`
  - A test plan or evaluation note

## Pull request checklist
- [ ] Firmware compiles on Arduino Mega (and Uno if you changed pins)
- [ ] Safety behavior unchanged or improved (no new accidental toggles)
- [ ] Documentation updated
