// The README's code examples, run as tests so that the README cannot drift from the code.
// Generated from the same snippets as the README.
using System.Linq;
using Xunit;

namespace PublicProjects.Tests;

public class PortugalPassaporteReadmeTests
{
    /// <summary>README: 1. Validate what the user typed</summary>
    [Fact]
    public void Tutorial1()
    {
        var typed = "C123456";
        if (PortugalPassaporte.Validate(typed) is null)
        {
            // Accept the value.
        }
        Assert.True(PortugalPassaporte.IsValid(typed));
    }

    /// <summary>README: 2. Tell the user what is wrong</summary>
    [Fact]
    public void Tutorial2()
    {
        static string Message(PortugalPassaporteError error) => error switch
        {
                PortugalPassaporteError.Characters => "This number contains characters that are not allowed.",
                PortugalPassaporteError.Length => "This number has the wrong number of characters.",
                PortugalPassaporteError.Checksum => "This number looks mistyped: its check digit does not match.",
                PortugalPassaporteError.Date => "The date of birth in this number is not a real date.",
                PortugalPassaporteError.Structure => "This number does not follow the issuing rules.",
            _ => "This number is not valid.",
        };

        var error = PortugalPassaporte.Validate("\u00a7123456");
        Assert.Equal("This number contains characters that are not allowed.", error is { } e ? Message(e) : "");
    }

    /// <summary>README: 3. Keep the validated value</summary>
    [Fact]
    public void Tutorial3()
    {
        static string Record(PortugalPassaporte id) => $"stored {id.Value.Length} characters";

        var id = PortugalPassaporte.Parse("C123456");
        Assert.Equal("C123456", id.Value);
        Assert.Equal("stored 7 characters", Record(id));
    }

    /// <summary>README: 4. Normalize before storing</summary>
    [Fact]
    public void Tutorial4()
    {
        Assert.Equal("C123456", PortugalPassaporte.Compact("C123456"));
    }

    /// <summary>README: 5. Check many values at once</summary>
    [Fact]
    public void Tutorial5()
    {
        string[] inputs = ["C123456", "\u00a7123456", ""];
        var accepted = inputs.Where(PortugalPassaporte.IsValid).ToArray();
        Assert.Equal(new[] { "C123456" }, accepted);

        var problems = inputs.Select(PortugalPassaporte.Validate).Where(error => error is not null).ToArray();
        Assert.Equal(2, problems.Length);
    }

    /// <summary>README: 6. Catch an invalid value</summary>
    [Fact]
    public void Tutorial6()
    {
        var thrown = Assert.Throws<PortugalPassaporteException>(() => PortugalPassaporte.Parse("\u00a7123456"));
        Assert.Equal(PortugalPassaporteError.Characters, thrown.Error);
        Assert.False(PortugalPassaporte.TryParse("\u00a7123456", out _));
    }
}
