from health186 import assess
lines="""Browser state connected
Browser skeleton False
Browser extension ready
Browser init149 node=1 authorized=1 gateway=1
Browser init149 result ok
Native152 SecTrustEvaluateWithError failed=0 ok=1
Native143 AXIsProcessTrusted count=1 true=1
Native143 CGPreflightScreenCaptureAccess count=2 true=2""".splitlines()
def run(*extra,age=0):
 return assess(lines+list(extra),{'time':100,'state':'connected'},100+age)
assert all(run().values())
assert not run(age=12)['live']
assert not run(age=-1)['live']
assert not run('Browser state disconnected')['chat']
assert not run('Browser extension missing')['extension']
assert run('Browser init149 node=1 authorized=0 gateway=1')['authorization_at_init'] is False
assert run('Browser init149 node=1 authorized=unknown gateway=1')['authorization_at_init'] is None
assert run('Native152 SecTrustEvaluateWithError failed=1 ok=1')['trust_observed'] is None
assert run('Native143 AXIsProcessTrusted count=2 true=1')['accessibility'] is None
assert run('Native143 CGPreflightScreenCaptureAccess count=3 true=0')['screen'] is False
print('10 checks OK')
