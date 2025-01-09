fs = import('fs')

public_tests = [
    '1ft-5in',
    '6ft',
]

foreach test : public_tests
    test(test, files('runner.py'), args : ['public', test, exe.full_path()])
endforeach
