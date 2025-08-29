#### decision

- rgb or spectral
- **cmakelist** or makefile only
- multi thread, grid render
- compatible with mitsuba xml?
- stats log
- eigen or **custom vec**
- future support for medium, subsurface



#### coding style

- naming conventions
  - namespace: camelcase
  - enum: ?
  - class: CamelCase
  - local variable, functions: camel_case
  - member variable: m_camel_case for plugins and scene, camel_case for others
  - filename: camel_case
  - macro, constexpr: MACRO_TEST
- features
  - use namespace
  - use shared_ptr
  - use auto **(local variables only)**
  - explicit captures in lambda expression



#### refractor

- [x] 整理CMake生成目录结构
  - [ ] 删除.dll.a
- [x] public/protected 成员



#### coding status

- [x] core
  - [x] main
  - [x] type
  - [x] ray
  - [x] spectrum
    - [x] spectrum to rgb
      - [ ] test
    - [ ] rgb to spectrum
    - [ ] switch to spectral sampling
  - [x] scene
    - [x] xml
- [x] math
  - [x] vector
  - [x] point
  - [x] frame
  - [x] distribution
    - [x] discrete
  - [ ] transform
- [ ] util
  - [ ] stat
  - [x] log
    - [x] beautify error prompt
- [x] integrator
  - [x] path
- [x] shape
  - [x] accelerator
  - [x] mesh and triangle
- [x] camera
  - [x] perspective
- [x] film
  - [x] hdr
  - [ ] ldr
- [x] sampler
  - [x] random
  - [x] low-disp
- [x] filter
  - [x] box
  - [x] gaussian
- [x] emitter
  - [x] area
- [x] texture
  - [ ] test float bitmap texture
- [x] bsdf
  - [x] phong
    - [x] specular sample
  - [x] dielectric