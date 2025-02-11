fs = import('fs')

tests = [
    'public/part2-1',
    'public/part2-2',
    'public/part2-3',
    'public/part2-4',
    'private/part2-5',
    'private/part2-6',
]

foreach test : tests
    test(test, files('runner.py'), args : [test, exe.full_path()])
endforeach
