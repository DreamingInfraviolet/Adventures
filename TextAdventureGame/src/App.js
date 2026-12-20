import React, { useState } from 'react'
import styled from 'styled-components'

const Page = styled.div`
  position: absolute;
  top: 0px;
  bottom: 0px;
  left: 0px;
  right: 0px;
  background-color: black;
  overflow: hidden;
`

const TextTerminal = styled.div`
  margin: auto;
  width: 80%;
`

class UnstyledTextInput extends React.Component {
  onKeyDown(event) {
    if (event.key === 'Enter') {
      this.props.onEnter(event.target.value);
      event.target.value = ''
    }
  }

  render() {
    return (
      <input type="text"
             className={this.props.className}
             autoFocus
             onBlur={() => {if (this.reference) {this.reference.focus()}}}
             onKeyDown={this.onKeyDown.bind(this)}
             ref={(input) => { this.reference = input }} />
    )
  }
}

const TextInput = styled(UnstyledTextInput)`
  margin: auto;
  width: 80%;
  display: block;
  background-color: #00CF41;
  border: none;
`

const splitAt = (str, index) => [str.slice(0, index), str.slice(index)]

const clamp = (x, min, max) => Math.min(max, Math.max(x, min))

const lerp = (a, b, t) => clamp((a + (b - a) * t), a, b)

const InvisibleSpan = styled.span`
  visibility: hidden;
`

class UnstyledParagraph extends React.Component {
  constructor(props) {
    super(props);
    this.state = {
      time: new Date().toLocaleString()
    };
  }

  render() {
    let [visibleText, invisibleText] = splitAt(this.props.text, lerp(0, this.props.text.length, this.props.progress))
    return (
      <p className={this.props.className}>
        {visibleText}<InvisibleSpan>{invisibleText}</InvisibleSpan>
      </p>
    )
  }
}

const Paragraph = styled(UnstyledParagraph)`
  color: #00CF41;
  // x y blur colour
  text-shadow: 0px 0px 5px #00CF41;
  font-family: "Courier", "Lucida Sans Unicode", "Lucida Grande", sans-serif;
  text-align: justify;
  text-justify: inter-word;
`

// const generateTicks = (time, characters, jitter) => {
//   let ticks = []

//   for (let i = 0; i < characters; ++i) {
//     ticks.push(0 + time / characters)
//   }

//   return ticks
// }


class App extends React.Component {
  constructor(props) {
    super(props)
    this.state = {
      iCurrentParagraph: 0,
      paragraphs: [{ progress: 0, text: "West of Arkham the hills rise wild, and there are valleys with deep woods that no axe has ever cut. There are dark narrow glens where the trees slope fantastically, and where thin brooklets trickle without ever having caught the glint of sunlight." }]
    };
  }

  tick() {
    let { iCurrentParagraph, paragraphs } = this.state
    if (paragraphs[iCurrentParagraph]) {
      paragraphs[iCurrentParagraph].progress += 1.0 / paragraphs[iCurrentParagraph].text.length

      if (paragraphs[iCurrentParagraph].progress >= 1) {
        iCurrentParagraph += 1
      }

      this.setState(state => ({
        ...state,
        paragraphs,
        iCurrentParagraph
      }));

    }
  }

  componentDidMount() {
    this.interval = setInterval(() => this.tick(), 10);
  }

  componentWillUnmount() {
    clearInterval(this.interval);
  }

  insertText(text) {
    this.setState(state => ({
      ...state,
      paragraphs: [...state.paragraphs, { text, progress: 0 }]
    }));
  }

  render() {
    return (
      <Page>
        <TextTerminal>
          {
            this.state.paragraphs.map((paragraph, index) => (
              <Paragraph key={index} progress={paragraph.progress} text={paragraph.text}/>
            ))
          }
        </TextTerminal>
        <TextInput onEnter={this.insertText.bind(this)}/>
      </Page>
    );
  }
}

export default App;
