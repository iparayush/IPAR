# Homebrew formula draft for IPAR v0.1.0-alpha.
# Replace <SHA256> after publishing the v0.1.0-alpha source archive tag on GitHub.

class Ipar < Formula
  desc "Statically typed, native compiled systems programming language"
  homepage "https://github.com/iparayush/IPAR"
  url "https://github.com/iparayush/IPAR/archive/refs/tags/v0.1.0-alpha.tar.gz"
  sha256 "REPLACE_WITH_SOURCE_TARBALL_SHA256"
  license "MIT"
  version "0.1.0-alpha"

  on_linux do
    depends_on "llvm"
  end

  def install
    system "make"
    bin.install "bin/iparc"
    lib.install "runtime/libipar_runtime.a"
    (include/"ipar").install "runtime/include/ipar_runtime.h"
    (pkgshare/"stdlib").install Dir["stdlib/*.ipar"]
  end

  test do
    (testpath/"hello.ipar").write <<~IPAR
      import "stdlib/math.ipar";

      fn main() {
        println("abs(-9) = " + to_string(abs(-9)));
      }
    IPAR

    system bin/"iparc", "build", testpath/"hello.ipar", "-o", testpath/"hello"
    assert_equal "abs(-9) = 9\n", shell_output(testpath/"hello")
  end
end
