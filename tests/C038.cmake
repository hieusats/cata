cmake_minimum_required(VERSION 3.21)
get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
execute_process(COMMAND mktemp -d .cata-tmp-XXXXXXXXXX
    OUTPUT_VARIABLE name OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
set(temp "${CMAKE_CURRENT_BINARY_DIR}/${name}")
if(NOT DEFINED PROBE)
    execute_process(COMMAND "${CMAKE_COMMAND}" -S "${root}" -B "${temp}/build" -G Ninja
        -DCMAKE_BUILD_TYPE=Release COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${CMAKE_COMMAND}" --build "${temp}/build" --target C038 --parallel 2
        COMMAND_ERROR_IS_FATAL ANY)
    set(PROBE "${temp}/build/cata-http")
endif()

find_program(python NAMES python3 REQUIRED)
file(COPY "${PROBE}" DESTINATION "${temp}/local é")
get_filename_component(binary "${PROBE}" NAME)
set(client [=[
import json, re, socket, subprocess, sys, time
from contextlib import contextmanager

binary = sys.argv[1]
expected = dict(status='ok', ready=True, loaded=True, model='cata-synthetic',
                service='strata', family='inkling', max_context=64, images=False,
                image_generation=False, api_key=False)

@contextmanager
def service(mode, count, dispatched, workers):
    p = subprocess.Popen([binary, mode, str(count)], stdin=subprocess.DEVNULL,
                         stdout=subprocess.PIPE, stderr=subprocess.PIPE, env={})
    try:
        prefix = b'ready' if mode == '--serve' else b'listening'
        announcement = p.stdout.readline(100)
        match = re.fullmatch(prefix + rb': http://127\.0\.0\.1:([0-9]+)\n', announcement)
        assert match and 0 < int(match[1]) < 65536, announcement
        yield int(match[1])
        out, err = p.communicate(timeout=5)
        assert p.returncode == 0 and not err, (p.returncode, err)
        assert out == f'closed dispatched={dispatched} workers={workers}\n'.encode(), out
        print(out.decode().strip())
    finally:
        if p.poll() is None:
            p.kill()
            p.wait()

def request(port, status, path='/health', fields=b'', body=b'', finish='wait', method='GET'):
    start = time.monotonic()
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.settimeout(4)
        s.connect(('127.0.0.1', port))
        head = f'{method} {path} HTTP/1.1\r\nHost: 127.0.0.1:{port}\r\n'.encode() + fields
        if finish != 'partial-header':
            head += b'\r\n'
        s.sendall(head + body)
        if finish == 'disconnect':
            print('client disconnected mid-body')
            return
        if finish == 'eof':
            s.shutdown(socket.SHUT_WR)
        wire = b''
        while True:
            chunk = s.recv(4096)
            if not chunk:
                break
            wire += chunk
            assert len(wire) <= 8192
        if status == 408:
            assert 0.8 <= time.monotonic() - start < 4
    headers, data = wire.split(b'\r\n\r\n', 1)
    line, *fields = headers.split(b'\r\n')
    assert line.startswith(f'HTTP/1.0 {status} '.encode()), line
    assert b'Connection: close' in fields and b'Content-Type: application/json' in fields
    assert f'Content-Length: {len(data)}'.encode() in fields
    print(method, path, status, 'EOF', data.decode())
    return json.loads(data)

if sys.argv[2] == 'ON':
    with service('--serve', 1, 1, 1) as port:
        if request(port, 200)['ready'] is not False:
            sys.exit('wrong readiness expectation')
    sys.exit(0)

with service('--serve', 8, 8, 1) as port:
    health = request(port, 200)
    assert health == expected and health['ready'] is True and health['loaded'] is True
    models = request(port, 200, '/v1/models')
    assert models['object'] == 'list'
    first, alias = models['data']
    assert first['id'] == health['model'] and first['owned_by'] == 'strata'
    assert first['status'] == {'value': 'loaded'} and first['limit'] == {'context': 64, 'output': 63}
    assert first['aliases'] == ['synthetic'] and first['created'] > 0
    assert alias == dict(first, id='synthetic', alias_of='cata-synthetic')
    assert request(port, 200, '/api/health') == expected
    assert request(port, 200, '/models') == models
    assert request(port, 200, '/models/cata%2Dsynthetic') == first
    assert request(port, 200, '/v1/models/synthetic') == alias
    assert request(port, 404, '/v1/models/unknown')['error']['code'] == 'model_not_found'
    assert request(port, 200) == expected

conflict = b'Content-Length: 3\r\ncOnTeNt-LeNgTh: 4\r\n'
for _ in range(2):
    with service('--cold', 1, 0, 0) as port:
        request(port, 400, fields=conflict)
with service('--cold', 2, 0, 0) as port:
    request(port, 400, fields=b'Content-Length: 4\r\n', body=b'ab', finish='eof')
    request(port, None, fields=b'Content-Length: 4\r\n', body=b'ab', finish='disconnect')
with service('--cold', 9, 0, 0) as port:
    request(port, 413, fields=b'Content-Length: 268435457\r\n')
    request(port, 400, fields=b'Content-Length: 268435456\r\n', finish='eof')
    request(port, 400, fields=b'Content-Length: -1\r\n')
    request(port, 400, fields=b'Content-Length: 1, 2\r\n')
    request(port, 400, fields=b'Transfer-Encoding: chunked\r\nContent-Length: 1\r\n')
    request(port, 403, fields=b'Origin: null\r\n')
    prefix = f'GET /health HTTP/1.1\r\nHost: 127.0.0.1:{port}\r\nX: '.encode()
    request(port, 431, fields=b'X: ' + b'x' * (16384 - len(prefix)), finish='partial-header')
    request(port, 408, fields=b'X: unfinished', finish='partial-header')
    request(port, 408, fields=b'Content-Length: 4\r\n', body=b'ab')
with service('--cold', 2, 2, 1) as port:
    request(port, 405, method='POST', fields=b'Content-Length: 4\r\n', body=b'abcd')
    assert request(port, 200, fields=b'Content-Length: 4\r\n', body=b'abcd') == expected

demo = subprocess.run([binary, '--demo'], input=b'', capture_output=True, timeout=8, env={})
assert demo.returncode == 0 and not demo.stderr, (demo.returncode, demo.stderr)
lines = demo.stdout.splitlines()
assert re.fullmatch(rb'ready: http://127\.0\.0\.1:[0-9]+', lines[0])
assert lines[1:3] == [b'GET /health', b'HTTP/1.0 200 OK'] and json.loads(lines[7]) == expected
assert lines[8:10] == [b'GET /v1/models', b'HTTP/1.0 200 OK']
assert json.loads(lines[14])['data'][0]['id'] == expected['model']
assert lines[15:] == [b'closed dispatched=2 workers=1']

for command, data, code, output in [(['--measure'], b'go\n', 0, b'ready\ndone 1 0 health.200.ready.64\n'),
                                    (['--measure'], b'go', 1, b'ready\n'),
                                    (['--measure'], b'no\n', 1, b'ready\n'),
                                    (['--serve', '0'], b'', 2, b''),
                                    (['--serve', '65'], b'', 2, b''),
                                    (['--serve', '1', '--host'], b'', 2, b'')]:
    p = subprocess.run([binary, *command], input=data, capture_output=True, timeout=6, env={})
    assert (p.returncode, p.stdout, p.stderr) == (code, output, b''), (p.returncode, p.stdout, p.stderr)
]=])

function(check wrong)
    execute_process(COMMAND "${python}" -I -B -u -c "${client}" "${temp}/local é/${binary}" "${wrong}"
        WORKING_DIRECTORY "${temp}" RESULT_VARIABLE result ERROR_VARIABLE error TIMEOUT 30)
    if(wrong AND result STREQUAL "1" AND error STREQUAL "wrong readiness expectation\n")
        message(FATAL_ERROR "wrong readiness expectation")
    endif()
    if(NOT result STREQUAL "0" OR NOT error STREQUAL "")
        message(FATAL_ERROR "C038 client failed (${result}): ${error}")
    endif()
endfunction()
if(WRONG_EXPECTATION)
    check(ON)
    return()
endif()
check(OFF)
execute_process(COMMAND "${CMAKE_COMMAND}" "-DPROBE=${PROBE}" -DWRONG_EXPECTATION=ON
    -P "${CMAKE_CURRENT_LIST_FILE}" WORKING_DIRECTORY "${temp}" RESULT_VARIABLE status ERROR_VARIABLE error)
if(status STREQUAL "0" OR NOT error MATCHES "wrong readiness expectation")
    message(FATAL_ERROR "The deliberately wrong readiness expectation did not fail: ${error}")
endif()
file(REMOVE_RECURSE "${temp}")
message(STATUS "C038 passed")
