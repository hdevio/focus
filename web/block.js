

const classic_books =
[

{title: "The Count of Monte Cristo", author: "Alexandre Dumas", year: 1846, url: "https://wikipedia.org/wiki/The_Count_of_Monte_Cristo"},
{title: "Moby-Dick", author: "Herman Melville", year: 1851, url: "https://wikipedia.org/wiki/Moby-Dick"}

]
const index = Math.floor(Math.random() * classic_books.length);
const book_element = document.getElementById("book-display")


book_element.innerHTML = `<a style="text-decoration: none; color: black" href="${classic_books[index].url}" target="_blank">${classic_books[index].title} (${classic_books[index].year})</a>`