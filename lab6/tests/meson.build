fs = import('fs')

tests = [
    'public/lab6-1',
    'public/lab6-2',
    'public/lab6-3',
    'public/lab6-4',
]

foreach test : tests
    test(test, files('runner.py'), args : [test, exe.full_path()])
endforeach
