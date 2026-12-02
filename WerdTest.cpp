/**
 * Unit Tests for the class
 **/

#include <gtest/gtest.h>
#include <string>
#include "Werd.h"

using std::string;

class WerdTest : public ::testing::Test
{
protected:
	WerdTest() {}			   // constructor runs before each test
	virtual ~WerdTest() {}	   // destructor cleans up after tests
	virtual void SetUp() {}	   // sets up before each test (after constructor)
	virtual void TearDown() {} // clean up after each test, (before destructor)
};

TEST_F(WerdTest, NewGameHasZeroGuesses)
{
	Werd game("Secret");
	EXPECT_EQ(0u, game.guesses());
}

TEST_F(WerdTest, NewGameHasZeroGuessesForDifferentSecret)
{
	Werd game("a");
	EXPECT_EQ(0u, game.guesses());
}

TEST_F(WerdTest, GuessesAccessorDoesNotChangeCount)
{
	Werd game("Secret");
	game.guess("Wrong!");
	EXPECT_EQ(1u, game.guesses());
	EXPECT_EQ(1u, game.guesses());
	EXPECT_EQ(1u, game.guesses());
}

TEST_F(WerdTest, GamesAreIndependent)
{
	Werd a("Secret");
	Werd b("Secret");
	a.guess("Wrong!");
	a.guess("Wrong!");
	EXPECT_EQ(2u, a.guesses());
	EXPECT_EQ(0u, b.guesses());
}

// return value

TEST_F(WerdTest, GuessCorrectWordReturnsTrue)
{
	Werd game("Secret");
	EXPECT_TRUE(game.guess("Secret"));
}

TEST_F(WerdTest, GuessWrongWordSameLengthReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Sekret"));
}

TEST_F(WerdTest, GuessCompletelyDifferentSameLengthReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("abcdef"));
}

TEST_F(WerdTest, GuessDifferingOnlyInFirstLetterReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Tecret"));
}

TEST_F(WerdTest, GuessDifferingOnlyInLastLetterReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Secres"));
}

TEST_F(WerdTest, GuessIsCaseSensitive)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("secret"));
	EXPECT_FALSE(game.guess("SECRET"));
	EXPECT_TRUE(game.guess("Secret"));
}

TEST_F(WerdTest, GuessShorterWordReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Secre"));
}

TEST_F(WerdTest, GuessLongerWordReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Secrets"));
}

TEST_F(WerdTest, GuessEmptyWordReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess(""));
}

TEST_F(WerdTest, GuessWithSpacesAndSymbolsMatchesExactly)
{
	Werd game("a b-c!");
	EXPECT_FALSE(game.guess("a b-c?"));
	EXPECT_TRUE(game.guess("a b-c!"));
}

TEST_F(WerdTest, SingleLetterSecret)
{
	Werd game("x");
	EXPECT_FALSE(game.guess("y"));
	EXPECT_FALSE(game.guess("X"));
	EXPECT_TRUE(game.guess("x"));
}

TEST_F(WerdTest, EmptySecretMatchesEmptyGuess)
{
	Werd game("");
	EXPECT_TRUE(game.guess(""));
	EXPECT_FALSE(game.guess("a"));
}

// guess counting

TEST_F(WerdTest, CorrectGuessIncrementsCount)
{
	Werd game("Secret");
	game.guess("Secret");
	EXPECT_EQ(1u, game.guesses());
}

TEST_F(WerdTest, WrongGuessSameLengthIncrementsCount)
{
	Werd game("Secret");
	game.guess("Sekret");
	EXPECT_EQ(1u, game.guesses());
}

TEST_F(WerdTest, ShorterGuessDoesNotIncrementCount)
{
	Werd game("Secret");
	game.guess("Secre");
	EXPECT_EQ(0u, game.guesses());
}

TEST_F(WerdTest, LongerGuessDoesNotIncrementCount)
{
	Werd game("Secret");
	game.guess("Secrets");
	EXPECT_EQ(0u, game.guesses());
}

TEST_F(WerdTest, MultipleGuessesAreCounted)
{
	Werd game("Secret");
	game.guess("aaaaaa");
	game.guess("bbbbbb");
	game.guess("cccccc");
	EXPECT_EQ(3u, game.guesses());
}

// guess limit (length of the secret)

TEST_F(WerdTest, CountReachesLimit)
{
	Werd game("ab");
	game.guess("xx");
	game.guess("yy");
	EXPECT_EQ(2u, game.guesses());
}

TEST_F(WerdTest, CountDoesNotPassLimit)
{
	Werd game("ab");
	game.guess("xx");
	game.guess("yy");
	game.guess("zz");
	EXPECT_EQ(2u, game.guesses());
}

TEST_F(WerdTest, CorrectGuessAfterLimitReturnsTrue)
{
	Werd game("ab");
	game.guess("xx");
	game.guess("yy");
	EXPECT_TRUE(game.guess("ab"));
}

TEST_F(WerdTest, WrongLengthGuessDoesNotUseUpLimit)
{
	Werd game("ab");
	game.guess("xx");
	game.guess("nope");
	game.guess("yy");
	EXPECT_EQ(2u, game.guesses());
}

// distance

TEST_F(WerdTest, DistanceIdenticalIsZero)
{
	Werd game("Secret");
	EXPECT_EQ(0u, game.distance("Secret"));
}

TEST_F(WerdTest, DistanceOneDifference)
{
	Werd game("Secret");
	EXPECT_EQ(1u, game.distance("Sekret"));
}

TEST_F(WerdTest, DistanceAllDifferent)
{
	Werd game("Secret");
	EXPECT_EQ(6u, game.distance("zzzzzz"));
}

TEST_F(WerdTest, DistanceIsCaseSensitive)
{
	Werd game("Secret");
	EXPECT_EQ(1u, game.distance("secret"));
}

TEST_F(WerdTest, DistanceShorterGuessReturnsSecretLength)
{
	Werd game("Secret");
	EXPECT_EQ(6u, game.distance("Secre"));
}

TEST_F(WerdTest, DistanceLongerGuessReturnsSecretLength)
{
	Werd game("Secret");
	EXPECT_EQ(6u, game.distance("Secrets"));
}

TEST_F(WerdTest, DistanceEmptyGuessReturnsSecretLength)
{
	Werd game("Secret");
	EXPECT_EQ(6u, game.distance(""));
}

TEST_F(WerdTest, DistanceDoesNotCountAsGuess)
{
	Werd game("Secret");
	game.distance("abcdef");
	EXPECT_EQ(0u, game.guesses());
}