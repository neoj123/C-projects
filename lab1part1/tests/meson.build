fs = import('fs')

public_tests = [
    'test',
]

foreach test : public_tests
    test(test, files('runner.py'), args : ['public', test, exe.full_path()])
endforeach
