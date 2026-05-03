#define print_x(x) print *, x

program main
    integer :: var1 = 10
    real :: pi = 3.14
    complex :: freq = -0.5
    character :: initial = 'A'
    character(len=6) :: full = 'ABCDEFG'
    logical :: isOkay = .true.

    print *, var1
    print *, pi
    print *, freq
    print *, initial
    print *, full
    print *, isOkay
    print_x(var1)
end program main
