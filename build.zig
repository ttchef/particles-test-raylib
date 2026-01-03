const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});

    const raylib = b.dependency("raylib", .{ .target = target, .optimize = optimize });
    const stb = b.dependency("stb", .{});

    const exe = b.addExecutable(.{
        .name = "particles_test_raylib",
        .root_module = b.createModule(.{
            .target = target,
            .optimize = optimize,
            .link_libc = true,
        }),
    });
    exe.addCSourceFile(.{ .file = b.path("main.c") });

    exe.addIncludePath(raylib.path("src/"));
    exe.addIncludePath(stb.path("."));

    exe.linkLibrary(raylib.artifact("raylib"));

    b.installArtifact(exe);

    const run_step = b.step("run", "Run the app");
    const run_cmd = b.addRunArtifact(exe);
    run_step.dependOn(&run_cmd.step);
    run_cmd.step.dependOn(b.getInstallStep());
    if (b.args) |args| run_cmd.addArgs(args);
}
