@.fmt = private unnamed_addr constant [6 x i8] c"%lld\0A\00", align 1
declare i32 @printf(ptr, ...)

define i32 @main() {
entry:
  %t0 = mul i64 250, 30
  %t1 = add i64 14, %t0
  %t2 = call i32 (ptr, ...) @printf(ptr @.fmt, i64 %t1)
  ret i32 0
}
