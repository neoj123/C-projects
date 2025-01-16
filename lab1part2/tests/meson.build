fs = import('fs')

tests = [
    'public/1-free',
    'public/2-free',
]

foreach test : tests
    test(test, files('runner.py'), args : [test, exe.full_path()])
endforeach
