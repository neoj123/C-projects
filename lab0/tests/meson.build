fs = import('fs')

python_tests = files(
    'check_output.py',
)

test('exe', exe)

foreach test : python_tests
    test(fs.stem(test), test, args : [exe.full_path()])
endforeach
