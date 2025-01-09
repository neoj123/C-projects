fs = import('fs')

public_tests = [
    '1-free',
    '2-free',
]

foreach test : public_tests
    test(test, files('runner.py'), args : ['public', test, exe.full_path()])
endforeach
