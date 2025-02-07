fs = import('fs')

tests = [
    'public/lab5-1',
    'public/lab5-2',
    'public/lab5-3',
    'public/lab5-4',
    'public/lab5-5',
]

foreach test : tests
    test(test, files('runner.py'), args : [test, exe.full_path()])
endforeach
