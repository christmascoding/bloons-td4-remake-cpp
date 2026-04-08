package
{
   import flash.display.MovieClip;
   
   internal class TrackPiece extends MovieClip
   {
      
      public var n7:TrackNode;
      
      public var n8:TrackNode;
      
      public var n9:TrackNode;
      
      public var n10:TrackNode;
      
      public var n20:TrackNode;
      
      public var n11:TrackNode;
      
      public var n30:TrackNode;
      
      public var n12:TrackNode;
      
      public var n21:TrackNode;
      
      public var n31:TrackNode;
      
      public var n13:TrackNode;
      
      public var n22:TrackNode;
      
      public var n32:TrackNode;
      
      public var n14:TrackNode;
      
      public var n23:TrackNode;
      
      public var n24:TrackNode;
      
      public var n33:TrackNode;
      
      public var n15:TrackNode;
      
      public var n25:TrackNode;
      
      public var n1:TrackNode;
      
      public var n16:TrackNode;
      
      public var n26:TrackNode;
      
      public var n2:TrackNode;
      
      public var n17:TrackNode;
      
      public var n27:TrackNode;
      
      public var n3:TrackNode;
      
      public var n18:TrackNode;
      
      public var n28:TrackNode;
      
      public var n4:TrackNode;
      
      public var n19:TrackNode;
      
      public var n29:TrackNode;
      
      public var n5:TrackNode;
      
      public var n6:TrackNode;
      
      public var nodes:Array;
      
      public var first:MovieClip;
      
      public var last:MovieClip;
      
      public var done:Boolean;
      
      public var locx:Number;
      
      public var locy:Number;
      
      public function TrackPiece()
      {
         super();
         this.init();
      }
      
      public function init() : *
      {
         this.nodes = new Array();
         var _loc1_:* = this.n1;
         var _loc2_:int = 1;
         while(_loc2_ < 100)
         {
            if(!this["n" + _loc2_])
            {
               break;
            }
            this.nodes.push(this["n" + _loc2_]);
            _loc2_++;
         }
         this.last = this["n" + (_loc2_ - 1)];
         this.first = this.n1;
      }
   }
}

